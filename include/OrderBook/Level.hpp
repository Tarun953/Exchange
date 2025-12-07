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


		/*void addOrder(Order* order)
		{
			if (tail == nullptr) [[unlikely]]
			{
				head = tail = order;
			}
			else [[likely]]
			{
				tail->next = order;
				order->prev = tail;
				tail = order;
			}
			orderIdToOrderMap[order->getOrderId()] = order;
		}

		void removeOrder(std::int64_t orderId)
		{
			auto orderIt = orderIdToOrderMap.find(orderId);
			if (orderIt == orderIdToOrderMap.end())
				return;
			Order* order = orderIt->second;
			removeOrder(order);
			orderIdToOrderMap.erase(orderIt);
			return;
		}

		void removeOrder(Order* order) {
			if (order == head)
			{
				head = order->next;
			}
			else
			{
				order->prev->next = order->next;
			}

			if (order == tail)
			{
				tail = order->prev;
			}
			else
			{
				order->next->prev = order->prev;
			}

			delete order;
			return;
		}*/
	};
}
#endif // !EXCHANGE_LEVEL_HPP