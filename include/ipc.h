#ifndef IPC_H
#define IPC_H
#include <stdint.h>
#include <stddef.h>

#define MAX_PAYLOAD 1024

enum proc_id 
{
    P_SUP = 1,
    P_MGR,
    P_SMP,
    P_CTL
};

enum msg_type 
{
    MSG_HEARTBEAT = 1,
    MSG_SENSOR_DATA,
    MSG_CONTROL_CMD,
    MSG_CONFIG_UPDATE,
    MSG_LOG
};

typedef struct __attribute__((__packed__)) msg_hdr
{
    uint32_t type, src, dst, seq;
    uint64_t ts_ms;
    uint32_t len, reserved;
} msg_hdr_t;

int ipc_server_listen(const char *path);
int ipc_accept(int server_fd);
int ipc_connect(const char *path);
int ipc_send(int fd, const void* buf, size_t len);
int ipc_recv(int fd, void* buf, size_t maxlen);

#endif
