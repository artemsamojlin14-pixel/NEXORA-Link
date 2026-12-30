#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <net/net.h>
#include <net/socket.h>
#include <netinet/in.h>
#include <net/select.h>
#include <sys/socket.h>
#include "http_server.h"

static int listener = -1;
static int network_initialized = 0;

static const char page[] =
"<!doctype html><html lang='en'><head><meta charset='utf-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>NEXORA Link</title><style>"
"*{box-sizing:border-box}body{margin:0;background:#080d18;color:#edf5ff;"
"font:16px -apple-system,BlinkMacSystemFont,Arial,sans-serif;padding:24px}"
".wrap{max-width:760px;margin:auto}.brand{color:#42d9f5;letter-spacing:5px;font-weight:800}"
".card{background:#17243a;border:1px solid #29415c;border-radius:16px;padding:20px;margin:16px 0}"
".muted{color:#91a0b8}.ok{color:#42d9f5}.tag{display:inline-block;padding:6px 10px;"
"border-radius:20px;background:#123748;color:#72e6fa;font-size:13px}"
"</style></head><body><main class='wrap'><div class='brand'>NEXORA LINK</div>"
"<h1>PS3 Remote Hub</h1><p class='muted'>Connected to your PlayStation 3.</p>"
"<section class='card'><span class='tag'>WEB LINK ACTIVE</span><h2>Console connection</h2>"
"<p class='ok'>Your iPhone reached the NEXORA HTTP service.</p>"
"<p class='muted'>This is the first network milestone. File transfer and live streaming "
"are not enabled in this build yet.</p></section>"
"<section class='card'><h2>Service status</h2><p>HTTP control panel: <b class='ok'>online</b></p>"
"<p>Media transfer: <b>not implemented</b></p><p>Video stream: <b>not implemented</b></p>"
"<p>Game controls: <b>not implemented</b></p></section>"
"<p class='muted'>Keep the PS3 and iPhone on the same local network.</p>"
"<p class='muted'>NEXORA Link · Development build</p></main></body></html>";

static void reply(int client, const char *status, const char *type, const char *body)
{
    char header[256];
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %lu\r\n"
        "Connection: close\r\nCache-Control: no-store\r\n\r\n",
        status, type, (unsigned long)strlen(body));
    if (n > 0) send(client, header, n, 0);
    send(client, body, strlen(body), 0);
}

int http_server_start(void)
{
    if (listener >= 0) return 1;

    if (netInitialize() == 0) network_initialized = 1;

    listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener < 0) return 0;

    int reuse = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));

    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(8080);

    if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 ||
        listen(listener, 3) < 0) {
        close(listener);
        listener = -1;
        return 0;
    }
    return 1;
}

int http_server_is_ready(void) { return listener >= 0; }

void http_server_poll(void)
{
    if (listener < 0) return;

    fd_set readset;
    FD_ZERO(&readset);
    FD_SET(listener, &readset);
    struct timeval zero = {0, 0};
    if (select(listener + 1, &readset, NULL, NULL, &zero) <= 0) return;

    int client = accept(listener, NULL, NULL);
    if (client < 0) return;

    FD_ZERO(&readset);
    FD_SET(client, &readset);
    struct timeval timeout = {0, 150000};
    if (select(client + 1, &readset, NULL, NULL, &timeout) > 0) {
        char request[1024];
        int count = recv(client, request, sizeof(request) - 1, 0);
        if (count > 0) {
            request[count] = 0;
            if (strncmp(request, "GET /api/status ", 16) == 0) {
                const char json[] = "{\"app\":\"NEXORA Link\",\"http\":\"online\","
                    "\"media_transfer\":\"not_implemented\","
                    "\"video_stream\":\"not_implemented\","
                    "\"game_stream\":\"not_implemented\"}";
                reply(client, "200 OK", "application/json; charset=utf-8", json);
            } else if (strncmp(request, "GET / ", 6) == 0 ||
                       strncmp(request, "GET /index.html ", 16) == 0) {
                reply(client, "200 OK", "text/html; charset=utf-8", page);
            } else {
                const char missing[] = "{\"error\":\"not_found\"}";
                reply(client, "404 Not Found", "application/json", missing);
            }
        }
    }
    close(client);
}

void http_server_stop(void)
{
    if (listener >= 0) close(listener);
    listener = -1;
    if (network_initialized) netDeinitialize();
    network_initialized = 0;
}
