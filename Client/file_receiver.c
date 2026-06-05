#include "file_receiver.h"
#include "../shared/net_util.h"
#include "network.h"
#include <stdio.h>
#include <stdlib.h>

int receive_file(socket_t sock, const char *filename) {
    Packet pkt;
    if (recv_packet(sock, &pkt) < 0) return -1;

    if (pkt.code == RESP_ERROR) {
        printf("Error: %s\n", pkt.data);
        return -1;
    }

    if (pkt.code != RESP_FILE_INFO) {
        printf("Unexpected response (expected file info)\n");
        return -1;
    }

    long long file_size = atoll(pkt.data);

    char filepath[MAX_PATH];
    snprintf(filepath, sizeof(filepath), "%s%c%s", DEFAULT_CLIENT_DIR, PATH_SEP, filename);

    MKDIR(DEFAULT_CLIENT_DIR);

    FILE *fp = fopen(filepath, "wb");
    if (!fp) {
        printf("Cannot create file: %s\n", filepath);
        return -1;
    }

    printf("Downloading '%s' (%lld bytes)...\n", filename, file_size);

    unsigned long total_bytes = 0;
    int last_pct = -1;
    while (1) {
        if (recv_packet(sock, &pkt) < 0) {
            fclose(fp);
            return -1;
        }

        if (pkt.code == RESP_FILE) {
            fwrite(pkt.data, 1, pkt.len, fp);
            total_bytes += pkt.len;
            if (file_size > 0) {
                int pct = (int)(total_bytes * 100 / file_size);
                if (pct != last_pct) {
                    printf("\rDownloading... %d%% (%lu/%lld bytes)", pct, total_bytes, file_size);
                    last_pct = pct;
                }
            } else {
                printf("\rReceived %lu bytes", total_bytes);
            }
        } else if (pkt.code == RESP_FILE_END) {
            break;
        } else if (pkt.code == RESP_ERROR) {
            fclose(fp);
            remove(filepath);
            printf("\nError: %s\n", pkt.data);
            return -1;
        } else {
            fclose(fp);
            printf("\nUnexpected response\n");
            return -1;
        }
    }

    fclose(fp);
    printf("\nFile '%s' downloaded successfully (%lu bytes).\n", filename, total_bytes);
    return 0;
}
