#ifndef EXCHANGE_ORDER_HPP
#define EXCHANGE_ORDER_HPP

#include "Common/types.hpp"
#include <string>
#include <sstream>
using namespace Common;

namespace OrderBook {

	class Order
	{
	public:

		OrderId client_order_id_ = orderId_INVALID;
		OrderId market_order_id_ = orderId_INVALID;
		Price price_ = price_INVALID;
		TickerId ticker_id_ = tickerId_INVALID;
		ClientId client_id_ = clientId_INVALID;
		Quantity quantity_ = quantity_INVALID;
		Side side_ = Side::INVALID;

		Order* next_order_ = nullptr;
		Order* prev_order_ = nullptr;

		Order() = default;
		Order(TickerId ticker_id, ClientId client_id, OrderId client_order_id, OrderId market_order_id, Price price, Side side, Quantity qty, Order* prev_order = nullptr, Order* next_order = nullptr);

		std::string toString() const;
	};
}

#endif // !EXHANGE_ORDER_HPP
