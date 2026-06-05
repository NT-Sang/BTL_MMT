#include "file_sender.h"
#include "../shared/net_util.h"
#include <stdio.h>
#include <sys/stat.h>

int send_file(socket_t sock, const char *filepath) {
    FILE *fp = fopen(filepath, "rb");
    if (!fp) {
        Packet pkt;
        pkt.code = RESP_ERROR;
        pkt.len = snprintf(pkt.data, BUFFER_SIZE, "File not found: %s", filepath);
        if (pkt.len >= BUFFER_SIZE) pkt.len = BUFFER_SIZE - 1;
        send_packet(sock, &pkt);
        return -1;
    }

    struct stat st;
    if (stat(filepath, &st) != 0) {
        fclose(fp);
        return -1;
    }
    long long file_size = st.st_size;

    Packet pkt;
    pkt.code = RESP_FILE_INFO;
    pkt.len = snprintf(pkt.data, BUFFER_SIZE, "%lld", file_size);
    if (pkt.len >= BUFFER_SIZE) pkt.len = BUFFER_SIZE - 1;
    send_packet(sock, &pkt);

    int n;
    while ((n = (int)fread(pkt.data, 1, BUFFER_SIZE, fp)) > 0) {
        pkt.code = RESP_FILE;
        pkt.len = n;
        if (send_packet(sock, &pkt) < 0) {
            fclose(fp);
            return -1;
        }
    }

    if (ferror(fp)) {
        fclose(fp);
        return -1;
    }

    pkt.code = RESP_FILE_END;
    pkt.len = 0;
    send_packet(sock, &pkt);

    fclose(fp);
    return 0;
}
