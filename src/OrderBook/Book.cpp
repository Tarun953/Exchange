#include "OrderBook/Book.hpp"

namespace OrderBook {
	
	void Book::addOrder(ClientId client_id, OrderId client_order_id, TickerId ticker_id, Price price, Side side, Quantity quantity) noexcept {
		const auto order_id = generateNewMarketOrderId();
		Order* new_order = new Order(ticker_id, client_id, client_order_id, order_id, price, side, quantity);
		switch (side)
		{
		case Side::BID:
		{
			auto& level = bids_by_price_.try_emplace(price, Level(price, side)).first->second;
			level.addOrderAtLevel(new_order);
			break;
		}
		case Side::ASK:
		{
			auto& level = ask_by_price_.try_emplace(price, Level(price, side)).first->second;
			level.addOrderAtLevel(new_order);
			break;
		}
		}
		order_id_to_order_[order_id] = new_order;
		return;
	}

	void Book::modifyOrder(ClientId client_id, OrderId order_id, TickerId ticker_id, Price price, Side side, Quantity quantity) noexcept {
		auto order_it = order_id_to_order_.find(order_id);
		if (order_it == order_id_to_order_.end())
		{
			// Send client the dialogue that the order_id does not exist
			return;
		}
		Order* existing_order = order_it->second;
		// There can be checks here that the existing order side and the new order side cannot be different as for that cancel and new order placement is required.
		// If the new quantity is greater than the existing quantity move it to the back of the level as the priority decreases
		// Otherwise the priority of the order remains same.
		return;
	}

	void Book::cancelOrder(ClientId client_id, OrderId order_id, TickerId ticker_id) noexcept {
		auto order_it = order_id_to_order_.find(order_id);
		if (order_it == order_id_to_order_.end())
		{
			// Send client the dialogue that the order_id does not exist
			return;
		}
		Order* existing_order = order_it->second;
		switch (existing_order->side_)
		{
		case Side::BID:
		{
			bids_by_price_[existing_order->price_].cancelOrderAtLevel(existing_order);
			break;
		}
		case Side::ASK:
		{
			ask_by_price_[existing_order->price_].cancelOrderAtLevel(existing_order);
			break;
		}
		}
		order_id_to_order_.erase(order_id_to_order_.find(order_id));

		delete existing_order;
		return;
	}
}