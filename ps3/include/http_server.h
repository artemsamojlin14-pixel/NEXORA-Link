#ifndef NEXORA_HTTP_SERVER_H
#define NEXORA_HTTP_SERVER_H

int http_server_start(void);
void http_server_poll(void);
void http_server_stop(void);
int http_server_is_ready(void);
const char *http_server_get_ip(void);

#endif
