#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <winsock2.h>
    #include <windows.h>
    #include <direct.h>
    #include <io.h>
    #define SOCKET_INIT WSADATA wsa; WSAStartup(MAKEWORD(2,2), &wsa)
    #define SOCKET_CLEANUP WSACleanup()
    typedef SOCKET socket_t;
    #define CLOSE_SOCKET(s) closesocket(s)
    #define GET_ERROR() WSAGetLastError()
    #define ISVALIDSOCKET(s) ((s) != INVALID_SOCKET)
    #define MKDIR(p) _mkdir(p)
    #define CHDIR(p) _chdir(p)
    #define GETCWD(b, s) _getcwd(b, s)
    #define PATH_SEP '\\'
    #define PATH_SEP_STR "\\"
#else
    #include <sys/socket.h>
    #include <netinet/in.h>
    #include <arpa/inet.h>
    #include <unistd.h>
    #include <dirent.h>
    #include <sys/stat.h>
    #include <errno.h>
    #define SOCKET_INIT
    #define SOCKET_CLEANUP
    typedef int socket_t;
    #define CLOSE_SOCKET(s) close(s)
    #define GET_ERROR() errno
    #define ISVALIDSOCKET(s) ((s) >= 0)
    #define MKDIR(p) mkdir(p, 0755)
    #define CHDIR(p) chdir(p)
    #define GETCWD(b, s) getcwd(b, s)
    #define PATH_SEP '/'
    #define PATH_SEP_STR "/"
    #define INVALID_SOCKET -1
    #define SOCKET_ERROR -1
#endif

#endif
