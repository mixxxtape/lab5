//Mishyna Daryna K-24 variant 25

#include <iostream>
#include <future>
#include <thread>
#include <chrono>
#include <syncstream>
using namespace std;
using namespace chrono_literals;

void work_task(const string& name, int duration_sec) {
    this_thread::sleep_for(chrono::seconds(duration_sec));
    osyncstream(std::cout) << name << endl;
}

void work() {
    auto start = chrono::steady_clock::now();
    auto futureA1 = async(launch::async, work_task, "A1", 7).share();
    auto futureA2 = async(launch::async, work_task, "A2", 1).share();

    auto futureB1 = async(launch::async, [futureA1]() mutable {
        futureA1.get();
        work_task("B1", 1);
        });

    auto futureB2 = async(launch::async, [futureA2]() mutable {
        futureA2.get();
        work_task("B2", 7);
        });

    auto futureC1 = async(launch::async, [futureA1]() mutable {
        futureA1.get();
        work_task("C1", 1);
        });

    auto futureC2 = async(launch::async, [futureA2]() mutable {
        futureA2.get();
        work_task("C2", 1);
        });

    auto futureD = async(launch::async, [&futureB1, &futureB2]() {
        futureB1.get();
        futureB2.get();
        work_task("D", 1);
        });

    futureC1.get();
    futureC2.get();
    futureD.get();

    auto end = chrono::steady_clock::now();
    cout << "Work is done! Time: "
        << chrono::duration_cast<chrono::seconds>(end - start).count()
        << " seconds" << endl;
}

int main() {
    work();
    return 0;
}

