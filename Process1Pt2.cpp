#include <unistd.h>
#include <iostream>

int main() {
    pid_t pid = fork();
    int counter = 0;
    int cycle = 0;

    if (pid < 0) {
        std::cout << "Fork Failed" << std::endl;
        return 1;
    }

    if (pid == 0) {
        // using exec to replace memory image of child process into process 2 file
        execlp("./Process2Pt2", "Process2Pt2", (char*)NULL);
    }
    else {
        // Parent process
        std::cout << "Parent : " << getpid() << ", Child : " << pid << " Cycle Number: " << cycle << std::endl;

        while (1) {
            //condition to print positive multiples of 3
            if (counter % 3 == 0) {
                std::cout << "Parent Cycle number: " << cycle << " - " << counter << " is a multiple of 3" << std::endl;
            }
           
            counter++;
            cycle++;
            sleep(1);
        }
    }

    return 0;
}
