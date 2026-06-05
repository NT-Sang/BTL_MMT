#include "parser.h"
#include "../shared/protocol.h"
#include <string.h>
#include <ctype.h>

int parse_command(const char *input, char *cmd, char *arg) {
    if (!input || !*input) return -1;

    while (*input == ' ') input++;

    if (*input == '\0') return -1;

    const char *space = strchr(input, ' ');
    if (space) {
        size_t cmd_len = space - input;
        if (cmd_len >= MAX_CMD) cmd_len = MAX_CMD - 1;
        strncpy(cmd, input, cmd_len);
        cmd[cmd_len] = '\0';
        while (*space == ' ') space++;
        strncpy(arg, space, MAX_PATH - 1);
        arg[MAX_PATH - 1] = '\0';
    } else {
        strncpy(cmd, input, MAX_CMD - 1);
        cmd[MAX_CMD - 1] = '\0';
        arg[0] = '\0';
    }

    for (char *p = cmd; *p; p++) *p = (char)tolower(*p);

    return 0;
}
