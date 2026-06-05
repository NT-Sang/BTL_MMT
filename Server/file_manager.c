#include "file_manager.h"
#include "../shared/net_util.h"

static char current_dir[MAX_PATH];
static char root_dir[MAX_PATH];

void init_file_manager(const char *default_dir) {
    MKDIR(default_dir);
    CHDIR(default_dir);
    GETCWD(root_dir, sizeof(root_dir));
    strcpy(current_dir, root_dir);
}

void reset_directory(void) {
    CHDIR(root_dir);
    GETCWD(current_dir, sizeof(current_dir));
}

int list_directory(socket_t sock) {
    Packet pkt;
    pkt.code = RESP_DATA;
    pkt.len = 0;

#ifdef _WIN32
    WIN32_FIND_DATA ffd;
    HANDLE hFind = FindFirstFile("*", &ffd);
    if (hFind == INVALID_HANDLE_VALUE) {
        pkt.len = snprintf(pkt.data, BUFFER_SIZE, "Cannot list directory");
        send_packet(sock, &pkt);
        return -1;
    }
    char *ptr = pkt.data;
    int remaining = BUFFER_SIZE;
    do {
        if (strcmp(ffd.cFileName, ".") == 0 || strcmp(ffd.cFileName, "..") == 0) continue;
        int n = snprintf(ptr, remaining, "%s\n", ffd.cFileName);
        if (n < 0 || n >= remaining) break;
        ptr += n;
        remaining -= n;
    } while (FindNextFile(hFind, &ffd) != 0);
    FindClose(hFind);
    pkt.len = (int)(ptr - pkt.data);
#else
    DIR *d = opendir(".");
    if (!d) {
        pkt.len = snprintf(pkt.data, BUFFER_SIZE, "Cannot list directory");
        send_packet(sock, &pkt);
        return -1;
    }
    struct dirent *entry;
    char *ptr = pkt.data;
    int remaining = BUFFER_SIZE;
    while ((entry = readdir(d)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        int n = snprintf(ptr, remaining, "%s\n", entry->d_name);
        if (n < 0 || n >= remaining) break;
        ptr += n;
        remaining -= n;
    }
    closedir(d);
    pkt.len = (int)(ptr - pkt.data);
#endif

    send_packet(sock, &pkt);
    return 0;
}

int change_directory(const char *dir) {
    char saved_dir[MAX_PATH];
    GETCWD(saved_dir, sizeof(saved_dir));

    if (CHDIR(dir) != 0) return -1;

    char new_dir[MAX_PATH];
    GETCWD(new_dir, sizeof(new_dir));

    if (!is_path_safe(new_dir)) {
        CHDIR(saved_dir);
        return -1;
    }

    strcpy(current_dir, new_dir);
    return 0;
}

int is_path_safe(const char *path) {
    char resolved[MAX_PATH];
#ifdef _WIN32
    if (_fullpath(resolved, path, MAX_PATH) == NULL) return 0;
#else
    if (realpath(path, resolved) == NULL) return 0;
#endif
    size_t root_len = strlen(root_dir);
    if (strncmp(resolved, root_dir, root_len) != 0) return 0;
    if (resolved[root_len] != '\0' && resolved[root_len] != PATH_SEP) return 0;
    return 1;
}

const char* get_current_dir(void) {
    return current_dir;
}
