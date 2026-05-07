#include <iostream>
#include <thread>
#include <semaphore>

using namespace std;

binary_semaphore sem1(0), sem2(0);

void runMeFirst() {
    cout << "Run me first." << endl;
    sem1.release();
}

void runMeSecond() {
    sem1.acquire();
    cout << "Run me second." << endl;
    sem2.release();
}

void runMeThird() {
    sem2.acquire();
    cout << "Run me third." << endl;
}

int main() {
    thread t1(runMeFirst);
    thread t2(runMeSecond);
    thread t3(runMeThird);

    t1.join();
    t2.join();
    t3.join();
    return 0;
}