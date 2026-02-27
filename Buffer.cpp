#include <iostream>
#include "Buffer.h"

Buffer::Buffer() {
    buffer_size = 0;
    in = 0;
    out = 0;
}

void Buffer::produce(int thread_id, int num) {
    // acquire a unique lock on the mutex mtx
    std::unique_lock<std::mutex> unique_lock(mtx);

    std::cout<<"thread"<<thread_id<<"produced"<<num<<"\n";

    // condition_variable.wait(unique_lock, lambda_function)
    not_full.wait(unique_lock, [this]() {return buffer_size != BUFFER_SIZE;});

    Add input to Buffer
    buffer[right] = num;

    //update appropriate fields
    right = (right+1) % BUFFER_SIZE;
    buffer_size++;

    //unlock unique_lock
    unique_lock.unlock();

    //notify a single thread that buffer isn't empty
    not_empty.notify_one();
}

//so, correct me if i m wrong, we enter in producer function (which means we want to produce a number in the queue), but wecheck if buffer has already reached its limit, with the help of condition variable(here, it is not_full), and with the help of that condition variable, we unlock the mtx as long as the buffer is full, and 
// how do we know that buffer is full? this contains buffer_size and we check if buffer_size != BUFFER_SIZE if this condition is true, then lambda function [this]() {return buffer_size != BUFFER_SIZE} is gonna return true, and hence, wait will unlock the mtx which can be used somewhere else..and not_full.wait keeps checking if the condition is still true.

// but i didn't get why we r not using mtx iinstead of unique_lock in the syntax
// condition_variable.wait(unique_lock, predicate);, predicate = lambda function i.e. [this]() {return condition;}

// bottom line - While predicate is false, sleep. <-V.V. Important
// mtx is a mutex object, and unique_lock is a seperate object that is constructed unsing mtx, and it locks mtx

// Actual behavior:

// If predicate is true → wait() does NOT block.

// If predicate is false → wait():

// unlocks the mutex

// puts the thread to sleep

// waits for notification

re-locks the mutex before continuing
int Buffer::consume(int thread_id) {
    //create lock
    // acquire the mtx using that lock
    //check if not_empty comes out to be true or false
    //if true, then wait, else u can move on
    //after the wait, get the result and cout it, update left, size, unlock the mutex mtx, return result

    std::unique_lock<std::mutexx> unique_lock_1(mtx);
    not_empty.wait(unique_lock_1, [this]() {return buffer_size != 0;} );
    int result = buffer[in];
    std::cout<<"thread"<<thread_id<<"consumed"<<result<<"\n";
    in = (in+1)%BUFFER_SIZE;
    buffer_size--;
    unique_lock.unlock();not_full.notify_one();
    return result;
    
}