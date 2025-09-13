#include "FunctionExecutionQueue.h"

FunctionExecutionQueue::FunctionExecutionQueue() :
    mutex(),
    executionList() {}

void FunctionExecutionQueue::add(const std::function<void()>& func) {
    std::lock_guard<std::mutex> lock(mutex);

    executionList.push_back(func);
}

void FunctionExecutionQueue::execute() {
	std::vector<std::function<void()>> localExecutionList;

	{	// Swap the vector to keep the lock as small as possible
		std::lock_guard<std::mutex> lock(mutex);

		executionList.swap(localExecutionList);
	}

    for (const auto& func : localExecutionList) {
        func();
    }
}

void FunctionExecutionQueue::clear() {
	std::lock_guard<std::mutex> lock(mutex);

	executionList.clear();
}

