#include <unistd.h>
#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/sem.h>

void lock(int semid){
    struct sembuf lock = {0, -1, 0};
    semop(semid, &op, 1);
}

void unlock(int semid){
    struct sembuf unlock = {0, 1, 0};
    semop(semid, &op, 1);
}

int main(int argc, char* argv[]) {
    //Copied shared memory variables for checking condtions
    int counter;
    int multiple;

    int shmid = std::stoi(argv[1]); //Converting shmid from P1 back to int
    int* var_shared = (int*)shmat(shmid, NULL, 0);  //Pointer to shared memory segment

    int semid = std::stoi(argv[2]); //Converting semid from P1 back to int

    while(1){   //Process waits until shared counter reaches 100 to print
        lock(semid);
        counter = var_shared[1];
        unlock(semid);

        if (counter > 100){
            break;
        }

        sleep(1);
    }

    while(1){
        lock(semid);
        counter = var_shared[1];
        multiple = var_shared[0];
        unlock(semid);

        if (counter > 500){ //Process ends when counter is above 500
            break;
        }

        //condition to print multiples of 3 using shared memory counter 
        if (counter % multiple == 0){
            std::cout << "Child Shared Counter: " << counter << " - " << counter << " is a multiple of " << multiple << std::endl;
        }

        sleep(1);
    }

    shmdt(var_shared);  //Detaching shared memory segement from variable

    return 0;
}
