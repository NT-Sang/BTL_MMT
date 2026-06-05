#ifndef FILE_SENDER_H
#define FILE_SENDER_H

#include "../shared/common.h"
#include "../shared/protocol.h"

int send_file(socket_t sock, const char *filepath);

#endif
