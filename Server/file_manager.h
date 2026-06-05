#ifndef FILE_MANAGER_H
#define FILE_MANAGER_H

#include "../shared/common.h"
#include "../shared/protocol.h"

void init_file_manager(const char *default_dir);
void reset_directory(void);
int list_directory(socket_t sock);
int change_directory(const char *dir);
const char* get_current_dir(void);
int is_path_safe(const char *path);

#endif
