#include <iostream>
#include <thread>
#include <chrono>
#include <semaphore>   // C++20
using namespace std;
using namespace std::chrono;

// ------------------------------------------------------------
//  TWO BINARY SEMAPHORES — used for handshaking
// ------------------------------------------------------------

// signal_to_producer starts at 1 → producer is allowed to run first
std::binary_semaphore signal_to_producer{1};

// signal_to_consumer starts at 0 → consumer must wait
std::binary_semaphore signal_to_consumer{0};

#define buff_size 5
int buff[buff_size];

// ------------------------------------------------------------
// PRODUCER THREAD
// ------------------------------------------------------------
void producer() {
    while (true) {

        // Wait until consumer gives permission (or first time it is already open)
        // Initial state: signal_to_producer = 1 → so producer runs first.
        signal_to_producer.acquire();
        cout << "Produced = ";

        // Fill buffer with squares: 0,1,4,9,16
        for (int i = 0; i < buff_size; ++i) {
            buff[i] = i * i;
            cout << buff[i] << " " << std::flush;
            std::this_thread::sleep_for(milliseconds(200));
        }

        cout << endl;

        // Tell consumer that buffer is ready to consume
        signal_to_consumer.release();
        // After this, consumer wakes up.
    }
}

// ------------------------------------------------------------
// CONSUMER THREAD
// ------------------------------------------------------------
void consumer() {
    while (true) {

        // Wait until producer signals that buffer is ready
        signal_to_consumer.acquire();
        cout << "Consumed = ";

        // Read buffer in reverse and clear it
        for (int i = buff_size - 1; i >= 0; --i) {
            cout << buff[i] << " " << std::flush;
            buff[i] = 0;  // clearing slot
            std::this_thread::sleep_for(milliseconds(200));
        }

        cout << endl << endl;

        // Tell producer that buffer is empty and it may fill again
        signal_to_producer.release();
    }
}

// ------------------------------------------------------------
// MAIN THREAD
// ------------------------------------------------------------
int main() {

    std::thread producer_thread(producer);
    std::thread consumer_thread(consumer);

    cout << "[Main] Starting producer-consumer demo...\n";

    producer_thread.join();
    consumer_thread.join();

    return 0;
}
