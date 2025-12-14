#ifndef MEMORY_POOL_HPP
#define MEMORY_POOL_HPP

#include <cstdint>
#include <vector>

namespace Common {

	template<typename T>
	class MemPool final
	{
	public:

		explicit MemPool(size_t num_blocks_) : store_(num_blocks_, { {}, 1 }), next_free_index_(0) {}

		template<typename... Args>
		T* allocate(Args... args) noexcept
		{
			ObjBlock* obj_block = &(store_[next_free_index_]);
			void* buffer = &(obj_block->storage_);
			T* ret = new(buffer) T(args...);
			obj_block->is_free_ = 0;
			updateNextFreeIndex();
			return ret;
		}

		void updateNextFreeIndex()
		{
			const auto initial_free_index = next_free_index_;
			while (!store_[next_free_index_].is_free_)
			{
				++next_free_index_;
				if (next_free_index_ == store_.size())
					next_free_index_ = 0;
				if (next_free_index_ == initial_free_index)
				{
					// Need to add proper handling in the case when we the memory pool gets full
					exit(EXIT_FAILURE);
				}
			}
			return;
		}

		void deallocate(const T* obj) noexcept
		{
			const int elem_index = (reinterpret_cast<const ObjBlock*>(obj) - &store_[0]);
			const_cast<T*>(obj)->~T();

			store_[elem_index].is_free_ = 1;
		}

		MemPool() = delete;
		MemPool(const MemPool&) = delete;
		MemPool(MemPool&&) = delete;
		MemPool& operator=(const MemPool&) = delete;
		MemPool& operator=(MemPool&&) = delete;

	private:
		struct ObjBlock {
			typename std::aligned_storage_t<sizeof(T), alignof(T)> storage_;
			std::uint8_t is_free_;
		};

		std::vector<ObjBlock> store_;
		size_t next_free_index_;
	};
}

#endif // !MEMORY_POOL_HPP
