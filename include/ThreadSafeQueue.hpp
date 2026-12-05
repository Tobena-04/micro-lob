#pragma once
#include <queue>
#include <mutex>
#include <condition_variable>
#include <utility>


template <typename T>
class ThreadSafeQueue {
    public:
        void push(T value){
            {
                std::lock_guard<std::mutex> lock(mutex_);
                queue_.push(std::move(value));
            }
            cv_.notify_one();
        }

        // Blocks until an item is available or setDone() was called and the 
        // queue has been drained. Returns false only when the queue is empty
        // AND done_ is true
        bool pop(T& out) {
            std::unique_lock<std::mutex> lock(mutex_);
            cv_.wait(lock, [this] { return !queue_.empty() || done_; });
            if (queue_.empty()) return false;

            out = std::move(queue_.front());
            queue_.pop();
            return true;
        }

        void setDone() {
            {
                std::lock_guard<std::mutex> lock(mutex_);
                done_ = true;
            }
            cv_.notify_all();
        }


    private:
        std::queue<T> queue_;
        std::mutex mutex_;
        std::condition_variable cv_;
        bool done_ = false;
};