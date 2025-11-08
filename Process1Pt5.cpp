#include <unistd.h>
#include <iostream>
#include <sys/wait.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <string>
#include <sys/sem.h>

void lock(int semid){   //Lock function which enforces that only one process can access the shared resources at a time
    struct sembuf lock = {0, -1, 0};
    semop(semid, &op, 1);
}

void unlock(int semid){  //Unlocks function that frees the locked semaphore, allowing another process to access shared resources
    struct sembuf unlock = {0, 1, 0};
    semop(semid, &op, 1);
}

int main() {
    //Variables for initializing shared memory
    int counter = 0;
    int multiple = 3;

    //Copied shared memory variables for checking condtions
    int count1;
    int mult1;

    //Creating sempahore counter
    int semid = semget(IPC_PRIVATE, 1, 0666 | IPC_CREAT);

    //Initializing Semaphore
    semctl(semid, 0, SETVAL, 1);

    //shmget is used to create new shared memory segment and it returns a int id representing the shared memory segment
    int shmid = shmget(IPC_PRIVATE, 2 * sizeof(int), 0666 | IPC_CREAT);

    //shmat is used to attach shared memory to a shared int array pointer that both processes can access for operations
    int* var_shared = (int *)shmat(shmid, NULL, 0); 

    //Using semaphore to lock shared resources and writing to shared memory
    lock(semid);
    var_shared [0] = multiple;
    var_shared [1] = counter;
    unlock(semid);
   
    pid_t pid = fork();

    if (pid < 0) {
        std::cout << "Fork Failed" << std::endl;
        return 1;
    }

    if (pid == 0) {
        
        // using exec to replace memory image of child process into process 2 file
        std::string shmid_str = std::to_string(shmid);  //Converting id into string so it can be used in exec function
        std::string semid_str =std::to_string(semid);   //Converting semaphore id into string so it can be used in exec function
        execlp("./Process2Pt5", "Process2Pt5", shmid_str.c_str(), semid_str.c_str(), (char*)NULL); 
    }
    else {
        lock(semid);
        count1 = var_shared[1];
        unlock(semid);
        
        std::cout << "Parent : " << getpid() << ", Child : " << pid << " Cycle Number: " << count1 << std::endl;

        // Parent process ends when counter reaches 500
        while (1) {
            lock(semid);
            count1 = var_shared[1];
            mult1 = var_shared[0];

            if (count1 > 500){
                unlock(semid); 
                break;
            } 

            //condition to print positive multiples of 3
            if (count1 % mult1 == 0) {
                std::cout << "Parent Shared Counter: " << count1 << " - " << count1 << " is a multiple of " << mult1 << std::endl;
            }
            
            var_shared[1]++;
            unlock(semid);
            sleep(1);
        }
    }

    shmdt(var_shared);  //Detaching shared memory segment from variable
    shmctl(shmid, IPC_RMID, nullptr);   //Deleting shared memory segment
    semctl(semid, 0, IPC_RMID); //Deleting created semaphore
    return 0;
}
