#ifndef EXCHANGE_LEVEL_HPP
#define EXCHANGE_LEVEL_HPP

#include "Common/types.hpp"
#include "OrderBook/Order.hpp"
#include "constants.hpp"
#include <unordered_map>

using namespace Common;

namespace OrderBook {

	class Level
	{
	public:
		/// <summary>
		/// This map is basically required to remove an order efficiently in O(1) lookup.
		/// This will not be required if we remove the case of cancelling an order.
		/// </summary>
		Side side_ = Side::INVALID;
		Price price_ = price_INVALID;
		Order* first_order_ = nullptr;
		Order* last_order_ = nullptr;
		std::unordered_map<OrderId, Order*> order_id_to_order_map_;

		explicit Level(Price price, Side side) : price_(price), side_(side), first_order_(nullptr), last_order_(nullptr)
		{
			order_id_to_order_map_.reserve(LEVEL_ORDER_ID_TO_ORDER_MAP_INITIAL_CAPACITY);
		}

		void addOrderAtLevel(Order* order) noexcept;

		void cancelOrderAtLevel(Order* order) noexcept;

		void moveOrderAtLevelToLast(Order* order) noexcept;
	};
}
#endif // !EXCHANGE_LEVEL_HPP