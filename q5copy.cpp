#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
int main() {
    int in = open("source.txt", O_RDONLY);
    if (in == -1) { perror("source.txt"); return 1; }
    int out = open("backup.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (out == -1) { perror("backup.txt"); close(in); return 1; }
    char buf[32];
    ssize_t n;
    while ((n = read(in, buf, sizeof(buf))) > 0) {
        ssize_t done = 0;
        while (done < n) {                 // handle partial writes
            ssize_t w = write(out, buf + done, n - done);
            if (w == -1) { perror("write"); return 1; }
            done += w;
        }
    }
    if (n == -1) { perror("read"); return 1; }
    close(in);
    close(out);
    return 0;
}
