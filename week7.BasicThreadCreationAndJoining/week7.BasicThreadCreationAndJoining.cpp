#include <iostream>
#include <thread>
#include <chrono>
//a time-consuming task-calculating Fibonacci recursively (inefficient on purpose)
unsigned long long fibonacci(int n) {
	if (n <= 1) return n;
	return fibonacci(n - 1) + fibonacci(n - 2);
}

//Function to run in a seperate thread
void timeConsumingTask(int n) {
	std::cout << "Thread started: calculating fibonacci(" << n << ")\n";
	unsigned long long result = fibonacci(n);
	std::cout << "Thread finished: fibonacci(" << n << ") = " << result << "\n";
}

int main() {
	int n = 40; // large enough to be time-consuming
	std::cout << "Main thread: starting a time-consuming task in a separate thread.\n"; 
	//start a new thread to run the time-consuming task
	std::thread worker(timeConsumingTask, n);
	//main thread continues to run
	for (int i =0; i < 5; ++i) {
		std::cout << "Main thread: working...\n";
		std::this_thread::sleep_for(std::chrono::milliseconds(500));
	}
	//Join the thread to wait for its completion
	worker.join();
	std::cout << "Main thread: time-consuming task completed.\n";

	return 0;
}