#include <unistd.h>
#include <iostream>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string>

int main() {
    int counter = 0;
    int multiple = 3;

    //shmget is used to create new shared memory segment and it returns a int id representing the shared memory segment
    int shmid = shmget(IPC_PRIVATE, 2 * sizeof(int), 0666 | IPC_CREAT);

    //shmat is used to attach shared memory to a shared int array pointer that both processes can access for operations
    int* var_shared = (int *)shmat(shmid, NULL, 0); 
    
    //Initializing shared variables
    var_shared [0] = multiple;
    var_shared [1] = counter;
   
    pid_t pid = fork();

    if (pid < 0) {
        std::cout << "Fork Failed" << std::endl;
        return 1;
    }

    if (pid == 0) {
        
        // using exec to replace memory image of child process into process 2 file
        std::string shmid_str = std::to_string(shmid);  //Converting id into string so it can be used in exec function
        execlp("./Process2Pt4", "Process2Pt4", shmid_str.c_str(), (char*)NULL);   
    }
    else {
        std::cout << "Parent : " << getpid() << ", Child : " << pid << " Cycle Number: " << var_shared[1] << std::endl;

        // Parent process ends when counter reaches 500
        while (var_shared[1] <= 500) {

            //condition to print positive multiples of 3
            if (var_shared[1] % var_shared[0] == 0) {
                std::cout << "Parent Shared Counter: " << var_shared[1] << " - " << var_shared[1] << " is a multiple of " << var_shared[0] << std::endl;
            }

            var_shared[1]++;
            sleep(1);
        }
    }

    shmdt(var_shared);  //Detaching shared memory segment from variable
    shmctl(shmid, IPC_RMID, nullptr);   //Deleting shared memory segment
    return 0;
}
