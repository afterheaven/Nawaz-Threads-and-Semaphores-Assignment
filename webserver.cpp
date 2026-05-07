#include <iostream>
#include <string>
#include <thread>
#include <mutex>
#include <chrono>
#include <condition_variable>
#include <queue>

using namespace std;

struct requestStructure {
    int request_id;
    string ip_address;
    string page_requested;
};

queue<requestStructure> msg_queue;
mutex mtx;
condition_variable cv;
mutex cout_mtx;

string webPages[10] = {
    "google.com",
    "facebook.com",
    "twitter.com",
    "linkedin.com",
    "github.com",
    "stackoverflow.com",
    "reddit.com",
    "youtube.com",
    "amazon.com",
    "netflix.com"
};

void listen() {
    while (true) {
        this_thread::sleep_for(chrono::seconds(1));
        requestStructure req;
        req.request_id = rand() % 1000;
        req.ip_address = "192.168.1." + to_string(rand() % 255);
        req.page_requested = webPages[rand() % 10];

        {
            lock_guard<mutex> lock(mtx);
            msg_queue.push(req);
        }
        cv.notify_one();
    }
}

void do_request(int thread_id) { // Added parameter
    while (true) {
        unique_lock<mutex> lock(mtx);
        cv.wait(lock, [] { return !msg_queue.empty(); });

        requestStructure req = msg_queue.front();
        msg_queue.pop();
        lock.unlock();

        {
            lock_guard<mutex> cout_lock(cout_mtx);
            cout << "thread " << thread_id << " completed request " 
                 << req.request_id << " requesting webpage " 
                 << req.page_requested << endl;
        }
    }
}

int main() {
    int n = 3; // 
    thread listener(listen);
    
    thread workers[3];
    for (int i = 0; i < n; i++) {
        workers[i] = thread(do_request, i + 1); // Pass thread ID
    }

    listener.join();
    for (int i = 0; i < n; i++) {
        workers[i].join();
    }
    return 0;

}
