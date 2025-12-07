#include "OrderBook/Level.hpp"

namespace OrderBook {

	void Level::addOrderAtLevel(Order* order) noexcept {
		// Add the order to the front as there are no orders present
		if (!first_order_) [[unlikely]]
		{
			first_order_ = last_order_ = order;
		}
		// Add the order to the last
		else
		{
			last_order_->next_order_ = order;
			order->prev_order_ = last_order_;
			last_order_ = order;
		}
		return;
	}

	void Level::cancelOrderAtLevel(Order* order) noexcept {
		if (!order->prev_order_)
		{
			order->prev_order_->next_order_ = order->next_order_;
		}

		if (!order->next_order_)
		{
			order->next_order_->prev_order_ = order->prev_order_;
		}
		return;
	}
}