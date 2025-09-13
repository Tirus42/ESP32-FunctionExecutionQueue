#pragma once

#include <vector>
#include <mutex>
#include <functional>

/**
 * Helper class to execute some code deferred or even in another thread.
 * All operations are thread-safe.
 */
class FunctionExecutionQueue {
	private:
		std::mutex mutex;
		std::vector<std::function<void()>> executionList;

	public:
		FunctionExecutionQueue();

		/**
		 * Adds a function for delayed execution.
		 */
		void add(const std::function<void()>& func);

		/**
		 * Executes all pending functions.
		 * Only keeps the lock to exchange the vector.
		 */
		void execute();

		/**
		 * Clears the execution list.
		 */
		void clear();
};
