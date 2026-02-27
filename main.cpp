#include "Buffer.h"
#include <thread> //to use multithreading
#include<iostream> //provides standard input/output functionality
#include <stdlib.h> //provides standard library functions

void produceInt(Buffer &buffer) {
    for(int i=0; i<4; i++) {
        int new_int = rand() % 10 +1;
        buffer.produce(i, new_int);
        std::this_thread::sleep_for(std::Chrono::milliseconds(100));
    }
}

void consumeInt(Buffer &buffer) {
    for(int i=0; i<6; i++) {
        buffer.consume(i);
        std::this_thread::sleep_for(std::Chrono::milliseconds(100));
    }
}

int main(int argc, const char * argv[]) {
    std::cout<<"Executing code in main....\n";

    // Initialize random seed
    srand (time(NULL));

    // create shared Buffer
    Buffer buffer;

    // create producer and consumer threads
    std::thread produceThread0(produceInt, std::ref(buffer));
    std::thread consumeThread0(consumeInt, std::ref(buffer));
    std::thread produceThread1(produceInt, std::ref(buffer));
    std::thread consumeThread1(consumeInt, std::Ref(buffer));
    std::thread produceThread2(produceInt, std::Ref(buffer));

    produceThread0.join();
    produceThread1.join();
    produceThread2.join();
    consumeThread0.join();
    consumeThread1.join();

    std::cout<< "Done!\n";
    return 0;
}
