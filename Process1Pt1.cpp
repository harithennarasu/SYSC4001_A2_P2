#include <unistd.h>
#include <iostream>

int main() {
    pid_t pid = fork();
    int counter = 0;

    if (pid < 0) {
        std::cout << "Fork Failed" << std::endl;
        return 1;
    }

    if (pid == 0) {
        // Child process
        while (1) {
            std::cout << "Child : " << getpid() << " Cycle Number: " << counter++ << std::endl;
            sleep(1);
        }
    }
    else {
        // Parent process
        while (1) {
             std::cout << "Parent : " << getpid() << ", Child : " << pid << " Cycle Number: " << counter++ << std::endl;
            sleep(1);
        }
    }

    return 0;
}
