#ifndef Buffer_h
#define Buffer_h

#include <mutex>
#include <condition_variable>
#include <stdio.h> //c style input output

#define BUFFER_CAPACITY 10

class Buffer {
    //Buffer fields
    int *buffer[BUFFER_CAPACITY];
    int buffer_size;
    int in;
    int out;

    //Fields for concurrency
    std::mutex mtx;
    std::condition_variable not_empty;
    std::condition_variable not_full;

public:
    // Place integer inside of Buffer
    void produce(int thread_id, int num);

    // Remove integer from Buffer
    void consume(int thread_id);
};

#endif /* Buffer_h */