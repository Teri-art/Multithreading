#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>

using namespace std;

int main() {
    int maxClients = 10;    
    int clientCount = 0;     
    bool clientsFinished = false; 

    mutex mtx;

    // Client 
    thread clientThread([&]() {
        for (int i = 0; i < maxClients; i++) {
            this_thread::sleep_for(chrono::seconds(1));
            unique_lock<mutex> lock(mtx);
            clientCount++;
            cout << "[Client] A client arrived. Total in queue: " << clientCount << endl;
        }
        unique_lock<mutex> lock(mtx);
        clientsFinished = true;
        });

    // Operator 
    thread operatorThread([&]() {
        while (true) {
            bool served = false;
            {
                unique_lock<mutex> lock(mtx);
                if (clientCount > 0) {
                    clientCount--;
                    cout << "[Operator] Served a client. Remaining in queue: " << clientCount << endl;
                    served = true;
                }
                else if (clientsFinished) {
                    break; 
                }
            }
            if (served) {
                this_thread::sleep_for(chrono::seconds(2)); 
            }
            else {
                this_thread::sleep_for(chrono::milliseconds(100)); 
            }
        }
        });

    clientThread.join();
    operatorThread.join();

    cout << "Queue processing completed." << endl;
    return 0;
}
