#include <string.h>
#include <stdio.h>
#include <unistd.h>
#include <errno.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <net/net.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include "http_server.h"

static int listener = -1;
static int network_initialized = 0;
static char server_ip[24] = "IP unavailable";

static const char page[] =
"<!doctype html><html lang='en'><head><meta charset='utf-8'>"
"<meta name='viewport' content='width=device-width,initial-scale=1'>"
"<title>NEXORA Link</title><style>"
"*{box-sizing:border-box}body{margin:0;background:#080d18;color:#edf5ff;"
"font:16px -apple-system,BlinkMacSystemFont,Arial,sans-serif;padding:24px}"
".wrap{max-width:680px;margin:auto}.brand{color:#42d9f5;letter-spacing:5px;font-weight:800}"
".card{background:#17243a;border:1px solid #29415c;border-radius:16px;padding:20px;margin:16px 0}"
".muted{color:#91a0b8}.warn{color:#ffc36a}.ok{color:#42d9f5}"
"</style></head><body><main class='wrap'><div class='brand'>NEXORA LINK</div>"
"<h1>iPhone to PS3</h1><section class='card'><h2>Screen mirroring</h2>"
"<p class='warn'>AirPlay receiver is not implemented in this build.</p>"
"<p class='muted'>This page is a local network diagnostic only. It does not receive or display iPhone video.</p>"
"</section><section class='card'><h2>Connection</h2><p class='ok'>HTTP service online</p>"
"<p>PS3 address: %s:8080</p></section><p class='muted'>NEXORA Link</p></main></body></html>";

static int send_all(int fd, const char *data, size_t length)
{
    size_t sent = 0;
    while (sent < length) {
        ssize_t n = send(fd, data + sent, length - sent, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) return 0;
        sent += (size_t)n;
    }
    return 1;
}

static void reply(int client, const char *status, const char *type, const char *body)
{
    char header[320];
    int n = snprintf(header, sizeof(header),
        "HTTP/1.1 %s\r\nContent-Type: %s\r\nContent-Length: %lu\r\n"
        "Connection: close\r\nCache-Control: no-store\r\n"
        "Access-Control-Allow-Origin: *\r\n\r\n",
        status, type, (unsigned long)strlen(body));
    if (n <= 0 || (size_t)n >= sizeof(header)) return;
    if (send_all(client, header, (size_t)n))
        send_all(client, body, strlen(body));
}

static void detect_ip(void)
{
    int probe = socket(AF_INET, SOCK_DGRAM, 0);
    if (probe < 0) return;
    struct sockaddr_in remote;
    memset(&remote, 0, sizeof(remote));
    remote.sin_family = AF_INET;
    remote.sin_port = htons(53);
    inet_pton(AF_INET, "1.1.1.1", &remote.sin_addr);
    if (connect(probe, (struct sockaddr *)&remote, sizeof(remote)) == 0) {
        struct sockaddr_in local;
        socklen_t len = sizeof(local);
        memset(&local, 0, sizeof(local));
        if (getsockname(probe, (struct sockaddr *)&local, &len) == 0 &&
            local.sin_addr.s_addr != INADDR_ANY) {
            const char *ip = inet_ntoa(local.sin_addr);
            if (ip) snprintf(server_ip, sizeof(server_ip), "%s", ip);
        }
    }
    close(probe);
}

const char *http_server_get_ip(void) { return server_ip; }

int http_server_start(void)
{
    if (listener >= 0) return 1;
    int net_result = netInitialize();
    if (net_result != 0) return 0;
    network_initialized = 1;
    listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listener < 0) {
        netDeinitialize();
        network_initialized = 0;
        return 0;
    }
    int reuse = 1;
    setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse));
    struct sockaddr_in address;
    memset(&address, 0, sizeof(address));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_ANY);
    address.sin_port = htons(8080);
    if (bind(listener, (struct sockaddr *)&address, sizeof(address)) < 0 ||
        listen(listener, 8) < 0) {
        close(listener);
        listener = -1;
        netDeinitialize();
        network_initialized = 0;
        return 0;
    }
    detect_ip();
    return 1;
}

int http_server_is_ready(void) { return listener >= 0; }

void http_server_poll(void)
{
    if (listener < 0) return;
    fd_set readset;
    FD_ZERO(&readset);
    FD_SET(listener, &readset);
    struct timeval wait = {0, 0};
    int ready = select(listener + 1, &readset, NULL, NULL, &wait);
    if (ready <= 0 || !FD_ISSET(listener, &readset)) return;
    int client = accept(listener, NULL, NULL);
    if (client < 0) return;
    struct timeval timeout = {2, 0};
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));
    setsockopt(client, SOL_SOCKET, SO_SNDTIMEO, &timeout, sizeof(timeout));
    char request[2048];
    size_t used = 0;
    int complete = 0;
    while (used < sizeof(request) - 1) {
        ssize_t n = recv(client, request + used, sizeof(request) - 1 - used, 0);
        if (n < 0 && errno == EINTR) continue;
        if (n <= 0) break;
        used += (size_t)n;
        request[used] = 0;
        if (strstr(request, "\r\n\r\n") != NULL) { complete = 1; break; }
    }
    if (complete && (strncmp(request, "GET / ", 6) == 0 ||
                     strncmp(request, "GET /index.html ", 16) == 0)) {
        char body[2048];
        snprintf(body, sizeof(body), page, server_ip);
        reply(client, "200 OK", "text/html; charset=utf-8", body);
    } else if (complete && strncmp(request, "GET /api/status ", 16) == 0) {
        char body[256];
        snprintf(body, sizeof(body),
            "{\"app\":\"NEXORA Link\",\"http\":\"online\","
            "\"airplay_receiver\":\"not_implemented\",\"ip\":\"%s\"}", server_ip);
        reply(client, "200 OK", "application/json; charset=utf-8", body);
    } else {
        const char missing[] = "{\"error\":\"not_found\"}";
        reply(client, complete ? "404 Not Found" : "400 Bad Request",
              "application/json; charset=utf-8", missing);
    }
    shutdown(client, SHUT_RDWR);
    close(client);
}

void http_server_stop(void)
{
    if (listener >= 0) {
        shutdown(listener, SHUT_RDWR);
        close(listener);
    }
    listener = -1;
    if (network_initialized) netDeinitialize();
    network_initialized = 0;
}
