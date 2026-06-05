#include "command_handler.h"
#include "file_manager.h"
#include "file_sender.h"
#include "../shared/net_util.h"

void handle_client(socket_t sock) {
    Packet pkt;

    reset_directory();

    while (1) {
        if (recv_packet(sock, &pkt) < 0) return;

        switch (pkt.code) {
            case CMD_DIR: {
                list_directory(sock);
                break;
            }
            case CMD_CD: {
                Packet resp;
                if (change_directory(pkt.data) == 0) {
                    resp.code = RESP_OK;
                    resp.len = snprintf(resp.data, BUFFER_SIZE, "Changed to: %s", get_current_dir());
                } else {
                    resp.code = RESP_ERROR;
                    resp.len = snprintf(resp.data, BUFFER_SIZE, "Directory not found: %s", pkt.data);
                }
                if (resp.len >= BUFFER_SIZE) resp.len = BUFFER_SIZE - 1;
                send_packet(sock, &resp);
                break;
            }
            case CMD_GET: {
                if (!is_path_safe(pkt.data)) {
                    Packet resp;
                    resp.code = RESP_ERROR;
                    resp.len = snprintf(resp.data, BUFFER_SIZE, "Access denied: %s", pkt.data);
                    if (resp.len >= BUFFER_SIZE) resp.len = BUFFER_SIZE - 1;
                    send_packet(sock, &resp);
                } else {
                    send_file(sock, pkt.data);
                }
                break;
            }
            default: {
                Packet resp;
                resp.code = RESP_ERROR;
                resp.len = snprintf(resp.data, BUFFER_SIZE, "Unknown command code: %d", pkt.code);
                if (resp.len >= BUFFER_SIZE) resp.len = BUFFER_SIZE - 1;
                send_packet(sock, &resp);
                break;
            }
        }
    }
}
