#ifndef NET_UTIL_H
#define NET_UTIL_H

#include "common.h"
#include "protocol.h"

int send_packet(socket_t sock, const Packet *pkt);
int recv_packet(socket_t sock, Packet *pkt);

#endif