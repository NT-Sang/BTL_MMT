#include "net_util.h"

int send_packet(socket_t sock, const Packet *pkt) {
    unsigned int total = sizeof(pkt->code) + sizeof(pkt->len) + pkt->len;
    const char *buf = (const char*)pkt;
    int sent = 0;
    while (sent < (int)total) {
        int n = send(sock, buf + sent, total - sent, 0);
        if (n <= 0) return -1;
        sent += n;
    }
    return 0;
}

int recv_packet(socket_t sock, Packet *pkt) {
    char *buf = (char*)pkt;
    int needed = sizeof(pkt->code) + sizeof(pkt->len);
    int received = 0;

    while (received < needed) {
        int n = recv(sock, buf + received, needed - received, 0);
        if (n <= 0) return -1;
        received += n;
    }

    unsigned int payload_len = pkt->len;
    if (payload_len > BUFFER_SIZE) return -1;
    if (payload_len > 0) {
        received = 0;
        while (received < (int)payload_len) {
            int n = recv(sock, pkt->data + received, payload_len - received, 0);
            if (n <= 0) return -1;
            received += n;
        }
    }
    if (payload_len < BUFFER_SIZE) pkt->data[payload_len] = '\0';
    else pkt->data[BUFFER_SIZE - 1] = '\0';

    return 0;
}