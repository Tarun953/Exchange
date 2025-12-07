#ifndef SPSC_QUEUE_HPP
#define SPSC_QUEUE_HPP

#include <atomic>
#include <vector>
#include <new>

namespace Common {

	/// <summary>
	/// This is a lockFree single producer single consumer queue
	/// Optimisations for a lock free queue is that you can check for full using bitwise operators if the size is a multiple of 2
	/// </summary>
	/// <typeparam name="T"></typeparam>
	template <typename T>
	class SPSCQueue
	{
	public:
		explicit SPSCQueue(int32_t capacity) : head(0), tail(0), capacity(capacity) {
			storage.resize(capacity);
		}
		~SPSCQueue() = default;

		SPSCQueue() = delete;
		SPSCQueue(const SPSCQueue&) = delete;
		SPSCQueue(SPSCQueue&&) = delete;
		SPSCQueue& operator=(const SPSCQueue&) = delete;
		SPSCQueue& operator=(SPSCQueue&&) = delete;

		template<typename U>
			requires std::is_convertible_v<U, T>
		bool try_enqueue(U message)
		{
			int tempHead = head.load(std::memory_order_relaxed);
			int nextHead = (tempHead + 1) % capacity;

			if (nextHead == tail.load(std::memory_order_acquire))
				return false;

			storage[tempHead] = std::forward<U>(message);
			head.store(nextHead, std::memory_order_release);
			return true;
		}

		bool try_dequeue(T& item)
		{
			int tempTail = tail.load(std::memory_order_relaxed);

			if (tempTail == head.load(std::memory_order_acquire))
				return false;

			item = std::move(storage[tempTail]);
			int nextTail = (tempTail + 1) % capacity;
			tail.store(nextTail, std::memory_order_release);
			return true;
		}

		bool is_empty() const noexcept
		{
			return (head.load(std::memory_order_acquire) == tail.load(std::memory_order_acquire));
		}

		int32_t is_full() const noexcept
		{
			return ((head.load(std::memory_order_acquire) + 1) % capacity) == tail.load(std::memory_order_acquire);
		}

	private:

		static constexpr std::size_t CACHE_LINE_SIZE = std::hardware_constructive_interference_size;

		const int32_t capacity;
		alignas(CACHE_LINE_SIZE) std::atomic<int> head;
		alignas(CACHE_LINE_SIZE) std::atomic<int> tail;
		std::vector<T> storage;
	};
}
#endif // !SPSC_QUEUE_HPP