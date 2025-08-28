#include <sys/socket.h>
#include <sys/un.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>

int ipc_server_listen(const char *path) 
{
    int server_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (server_fd < 0) 
    {
        perror("socket");
        return -1;
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);
    unlink(path);

    if (bind(server_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) 
    {
        perror("bind");
        close(server_fd);
        return -1;
    }

    if (listen(server_fd, 16) < 0) 
    {
        perror("listen");
        close(server_fd);
        return -1;
    }

    return server_fd;
}

int ipc_accept(int server_fd) 
{
    int client_fd = accept(server_fd, NULL, NULL);
    if (client_fd < 0) 
    {
        perror("accept");
        return -1;
    }
    return client_fd;
}

int ipc_connect(const char *path) 
{
    int client_fd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (client_fd < 0) 
    {
        perror("socket");
        return -1;
    }

    struct sockaddr_un addr;
    memset(&addr, 0, sizeof(addr));
    addr.sun_family = AF_UNIX;
    strncpy(addr.sun_path, path, sizeof(addr.sun_path) - 1);

    if (connect(client_fd, (struct sockaddr*)&addr, sizeof(addr)) < 0) 
    {
        perror("connect");
        close(client_fd);
        return -1;
    }

    return client_fd;
}

int ipc_send(int fd, const void* buf, size_t len) 
{
    const char* p = buf;
    size_t n = 0;
    while (n < len) 
    {
        ssize_t sent = send(fd, p + n, len - n, 0);
        if (sent <= 0) 
        {
            if (errno == EINTR) continue;
            perror("send");
            return -1;
        }
        n += sent;
    }
    return (int)n;
}

int ipc_recv(int fd, void* buf, size_t maxlen) 
{
    return recv(fd, buf, maxlen, 0);
}
