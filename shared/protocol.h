#ifndef PROTOCOL_H
#define PROTOCOL_H

#define SERVER_PORT 8888
#define BUFFER_SIZE 8192
#define MAX_PATH 260
#define MAX_CMD 64
#define DEFAULT_SERVER_DIR "server_files"
#define DEFAULT_CLIENT_DIR "client_files"

typedef unsigned char byte;

typedef enum {
    CMD_DIR = 0x01,
    CMD_CD  = 0x02,
    CMD_GET = 0x03
} CommandCode;

typedef enum {
    RESP_OK       = 0x10,
    RESP_ERROR    = 0x11,
    RESP_DATA     = 0x12,
    RESP_FILE      = 0x13,
    RESP_FILE_END  = 0x14,
    RESP_FILE_INFO = 0x15
} ResponseCode;

#pragma pack(push, 1)
typedef struct {
    byte code;
    unsigned int len;
    char data[BUFFER_SIZE];
} Packet;
#pragma pack(pop)

#endif
