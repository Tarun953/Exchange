#include "OrderBook/Order.hpp"

namespace OrderBook {

	Order::Order(TickerId ticker_id, ClientId client_id, OrderId client_order_id, OrderId market_order_id, Price price, Side side, Quantity qty, Order* prev_order, Order* next_order) :
		ticker_id_(ticker_id),
		client_id_(client_id),
		client_order_id_(client_order_id),
		market_order_id_(market_order_id),
		price_(price),
		side_(side),
		quantity_(qty),
		prev_order_(prev_order),
		next_order_(next_order) {
	}

	std::string Order::toString() const {
		std::stringstream ss{};
		ss << "Order "
			<< "{ticker: " << tickerIdToString(ticker_id_)
			<< " client: " << clientIdToString(client_id_)
			<< " clientOrderId: " << orderIdToString(client_order_id_)
			<< " marketOrderId: " << orderIdToString(market_order_id_)
			<< " price: " << priceToString(price_)
			<< " side: " << sideToString(side_)
			<< " quantity: " << quantityToString(quantity_)
			<< "}";
		return ss.str();
	}
}