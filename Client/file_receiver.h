#ifndef FILE_RECEIVER_H
#define FILE_RECEIVER_H

#include "../shared/common.h"
#include "../shared/protocol.h"

int receive_file(socket_t sock, const char *filename);

#endif
