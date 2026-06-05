#include "../shared/common.h"
#include "../shared/protocol.h"
#include "command_handler.h"
#include "file_manager.h"
#include <stdio.h>

int main(int argc, char *argv[]) {
    SOCKET_INIT;

    int port = SERVER_PORT;
    if (argc > 1) port = atoi(argv[1]);

    socket_t server = socket(AF_INET, SOCK_STREAM, 0);
    if (!ISVALIDSOCKET(server)) {
        printf("Failed to create socket\n");
        SOCKET_CLEANUP;
        return 1;
    }

    int opt = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, (const void*)&opt, sizeof(opt));

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        printf("Bind failed\n");
        CLOSE_SOCKET(server);
        SOCKET_CLEANUP;
        return 1;
    }

    listen(server, 5);
    printf("Server listening on port %d...\n", port);

    init_file_manager(DEFAULT_SERVER_DIR);

    while (1) {
        struct sockaddr_in client_addr;
        int addr_len = sizeof(client_addr);
        socket_t client = accept(server, (struct sockaddr*)&client_addr, &addr_len);
        if (!ISVALIDSOCKET(client)) continue;

        printf("Client connected: %s\n", inet_ntoa(client_addr.sin_addr));
        handle_client(client);
        CLOSE_SOCKET(client);
        printf("Client disconnected\n");
    }

    CLOSE_SOCKET(server);
    SOCKET_CLEANUP;
    return 0;
}
