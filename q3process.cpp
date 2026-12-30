#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
using namespace std;
int main() {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }
    if (pid == 0) {
        cout << "Child PID: " << getpid() << endl;
        exit(0);
    }
    if (wait(NULL) == -1) { perror("wait"); return 1; }
    cout << "Parent PID: " << getpid() << endl;
    cout << "Child completed" << endl;
    return 0;
}
