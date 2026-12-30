#include <iostream>
#include <cstdio>
#include <cerrno>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
using namespace std;
int main() {
    if (mkfifo("msg_fifo", 0666) == -1 && errno != EEXIST) { perror("mkfifo"); return 1; }
    cout << "Receiver waiting..." << endl;
    int fd = open("msg_fifo", O_RDONLY);
    if (fd == -1) { perror("open"); return 1; }
    char buf[100];
    ssize_t n = read(fd, buf, sizeof(buf) - 1);
    if (n == -1) { perror("read"); return 1; }
    buf[n] = '\0';
    cout << "Received: " << buf << endl;
    close(fd);
    unlink("msg_fifo");
    return 0;
}
