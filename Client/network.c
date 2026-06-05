#include "network.h"
#include "../shared/net_util.h"

socket_t connect_to_server(const char *ip, int port) {
    socket_t sock = socket(AF_INET, SOCK_STREAM, 0);
    if (!ISVALIDSOCKET(sock)) return INVALID_SOCKET;

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        CLOSE_SOCKET(sock);
        return INVALID_SOCKET;
    }
    return sock;
}

void disconnect(socket_t sock) {
    CLOSE_SOCKET(sock);
}
