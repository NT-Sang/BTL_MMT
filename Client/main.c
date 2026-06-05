#include "../shared/common.h"
#include "../shared/protocol.h"
#include "../shared/net_util.h"
#include "parser.h"
#include "network.h"
#include "file_receiver.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
    SOCKET_INIT;

    const char *ip = "127.0.0.1";
    int port = SERVER_PORT;
    if (argc > 1) ip = argv[1];
    if (argc > 2) port = atoi(argv[2]);

    socket_t sock = connect_to_server(ip, port);
    if (!ISVALIDSOCKET(sock)) {
        printf("Cannot connect to server %s:%d\n", ip, port);
        SOCKET_CLEANUP;
        return 1;
    }

    printf("Connected to server %s:%d\n", ip, port);
    printf("Available commands: dir, cd <dir>, get <file>, quit\n");

    char input[512];
    char cmd[MAX_CMD];
    char arg[MAX_PATH];

    while (1) {
        printf("> ");
        if (!fgets(input, sizeof(input), stdin)) break;

        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') input[len - 1] = '\0';

        if (parse_command(input, cmd, arg) < 0) continue;

        if (strcmp(cmd, "quit") == 0 || strcmp(cmd, "exit") == 0) break;

        Packet pkt;

        if (strcmp(cmd, "dir") == 0) {
            pkt.code = CMD_DIR;
            pkt.len = 0;
        } else if (strcmp(cmd, "cd") == 0) {
            if (arg[0] == '\0') {
                printf("Usage: cd <directory>\n");
                continue;
            }
            pkt.code = CMD_CD;
            pkt.len = (unsigned int)strlen(arg);
            strcpy(pkt.data, arg);
        } else if (strcmp(cmd, "get") == 0) {
            if (arg[0] == '\0') {
                printf("Usage: get <filename>\n");
                continue;
            }
            pkt.code = CMD_GET;
            pkt.len = (unsigned int)strlen(arg);
            strcpy(pkt.data, arg);
        } else {
            printf("Unknown command: %s\n", cmd);
            printf("Available: dir, cd <dir>, get <file>, quit\n");
            continue;
        }

        if (send_packet(sock, &pkt) < 0) {
            printf("Send failed\n");
            break;
        }

        if (strcmp(cmd, "get") == 0) {
            receive_file(sock, arg);
        } else {
            Packet resp;
            if (recv_packet(sock, &resp) < 0) {
                printf("Receive failed\n");
                break;
            }
            if (resp.code == RESP_OK || resp.code == RESP_DATA) {
                printf("%s\n", resp.data);
            } else if (resp.code == RESP_ERROR) {
                printf("Error: %s\n", resp.data);
            }
        }
    }

    disconnect(sock);
    SOCKET_CLEANUP;
    return 0;
}
