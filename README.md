# Operating Systems Lab, CSC-217(L) Final Exam

## How to run (Ubuntu)
    sudo apt update && sudo apt install -y g++ git

## Q1. Named pipe
Terminal 1:

    cd q1
    g++ receiver.cpp -o receiver
    ./receiver

Terminal 2:

    cd q1
    g++ sender.cpp -o sender
    ./sender

Output: sender shows `Sent: Hello OS`; receiver shows `Received: Hello OS`.

- b) `mkfifo()`
- c) `unlink()` removes the FIFO's name from the file system once it is no longer needed.
- d) `mq_send()` adds a message, with a priority, to a POSIX message queue.
- e) `mq_receive()` removes and returns the oldest of the highest-priority messages in the queue.
- f) `mq_close()`
- g) `O_RDONLY`

## Q2. CPU scheduling

### a) FCFS

    |     P1     |  P2  |  P3  |
    0            5      7      9

Waiting = start - arrival: P1 = 0, P2 = 5 - 1 = 4, P3 = 7 - 6 = 1

### b) SRTF

    | P1 |  P2  |     P1     |  P3  |
    0    1      3            7      9

At t=1, P2 (2 ms) is shorter than P1 (4 ms left), so P1 is preempted.
At t=6, P1 has 1 ms left and P3 needs 2 ms, so P1 continues.

Waiting = completion - arrival - burst: P1 = 7 - 0 - 5 = 2, P2 = 3 - 1 - 2 = 0, P3 = 9 - 6 - 2 = 1

- c) P2 finishes first (t = 3 ms).
- d) First preemption is at t = 1 ms.
- e) P2 turnaround under FCFS = 7 - 1 = 6 ms.
- f) FCFS average = (0+4+1)/3 = 1.67 ms. SRTF average = (2+0+1)/3 = 1.00 ms. SRTF is lower.

## Q3. Processes and shared resources

    cd q3
    g++ process.cpp -o process
    ./process

The child prints its PID and exits. `wait()` makes the parent pause until then, so the child's line always appears first.

- b) An orphan process is one still running after its parent has terminated; it is adopted by init or a subreaper.
- c) `exit(0)` indicates successful termination.
- d) An exec function replaces the current process image with a new program; the PID stays the same.
- e) `O_CREAT` creates the file if it does not exist (a permission mode must be given).
- f) Shared memory is a memory region mapped by several processes, used for fast communication. Access usually needs synchronisation.

## Q4. Shell scripting

    cd q4
    bash task.sh      # enter 3

The loop runs n times with i from 1 to n, creating and displaying one folder per pass.

- b) `mkdir`
- c) `bash task.sh`
- d) The full path of the current working directory.
- e) The first command-line argument given to the script.
- f) `done`
- g) `>` creates or overwrites a file; `>>` creates or appends to it.

## Q5. File copying and processes

    cd q5
    echo "Operating Systems Lab" > source.txt
    echo "OLD CONTENT that must disappear" > backup.txt
    cat backup.txt
    g++ copy.cpp -o copy
    ./copy
    cat backup.txt

The second `cat` shows only `Operating Systems Lab`, because `O_TRUNC` discards the old contents.

- b) Only the 10 bytes returned by `read()` are valid data; the rest of the buffer is leftover or uninitialised.
- c) `close()` releases the file descriptor and its resources.
- d) `<fcntl.h>`
- e) One new process.
- f) Read permission.
- g) `sem_post()`
