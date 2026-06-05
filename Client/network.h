#ifndef NETWORK_H
#define NETWORK_H

#include "../shared/common.h"
#include "../shared/protocol.h"

socket_t connect_to_server(const char *ip, int port);
void disconnect(socket_t sock);

#endif
