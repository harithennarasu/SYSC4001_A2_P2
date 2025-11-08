#include <unistd.h>
#include <iostream>

int main() {
    int counter = 0;
    int cycle = 0;

    //Prints until counter reaches -500
    std::cout << "Child : " << getpid() << " Cycle Number: " << cycle << std::endl;
    while(counter >= -500){

        //condition to print negative multiples of 3
        if (counter % 3 == 0) {
                std::cout << "Cycle number: " << cycle << " - " << counter << " is a multiple of 3" << std::endl;
            }
           
        counter--;
        cycle++;
        sleep(1);
       
    }
    return 0;
}
