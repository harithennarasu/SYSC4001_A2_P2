#include <unistd.h>
#include <iostream>
#include <sys/wait.h>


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
        execlp("./Process2Pt3", "Process2Pt3", (char*)NULL);       
    }
    else {
        // Parent process
        while (1) {
            //On initial cycle parent prints normally
            if (cycle == 0){
                std::cout << "Parent : " << getpid() << ", Child : " << pid << " Cycle Number: " << cycle << std::endl;

                //condition to print positive multiples of 3
                if (counter % 3 == 0) {
                    std::cout << "Cycle number: " << cycle << " - " << counter << " is a multiple of 3" << std::endl;
                }
            }

            counter++;
            cycle++;

            //Waiting until process 2 finishes executing and once verified, Process 1 resumes (ends)
            int Exit_Status;
            pid_t status_p2 = waitpid(pid, &Exit_Status, WNOHANG);

            //When true, process two has finished terminating and process 1 ends
            if (status_p2 == pid){
                std::cout << "Process 2 Finished" << std::endl;
                break;
            }
            
            //When Process is still running process one waits
            if(status_p2 == 0){
                sleep(1);
            }

            sleep(1);
        }
    }
    return 0;
}
