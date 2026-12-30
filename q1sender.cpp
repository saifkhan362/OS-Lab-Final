#include <iostream>
#include <cstdio>
#include <cstring>
#include <fcntl.h>
#include <unistd.h>
using namespace std;
int main() {
    int fd = open("msg_fifo", O_WRONLY);
    if (fd == -1) { perror("open"); return 1; }
    const char *msg = "Hello OS";
    if (write(fd, msg, strlen(msg)) == -1) { perror("write"); return 1; }
    cout << "Sent: " << msg << endl;
    close(fd);
    return 0;
}
