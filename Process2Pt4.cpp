#include <unistd.h>
#include <iostream>
#include <sys/ipc.h>
#include <sys/shm.h>

int main(int argc, char* argv[]) {

    int shmid = std::stoi(argv[1]); //Converting id from P1 back to int
    int* var_shared = (int*)shmat(shmid, NULL, 0);  //Pointer to shared memory segment

    while(var_shared[1] < 100){ //Process waits until shared counter reaches 100 to print
        sleep(1);
    }

    while(var_shared[1] <= 500){ //Process runs until shared counter reaches 500
        //condition to print negative multiples of 3
        if (var_shared[1] % 3 == 0) {
                std::cout << "Child Shared Counter: " << var_shared[1] << " - " << var_shared[1] << " is a multiple of " << var_shared[0] << std::endl;
            }
           
        sleep(1);
       
    }
    shmdt(var_shared);  //Detaching shared memory segement from variable
    return 0;
}
