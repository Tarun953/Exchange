#ifndef EXCHANGE_BOOK_HPP
#define EXCHANGE_BOOK_HPP

#include "Common/Logger.hpp"
#include "OrderBook/Level.hpp"
#include "OrderBook/Order.hpp"
#include "Common/types.hpp"
#include "constants.hpp"
#include <map>
#include <unordered_map>

using namespace Common;

namespace OrderBook {

	class Book
	{
	public:

		explicit Book(TickerId ticker_id) : ticker_id_(ticker_id) {
			order_id_to_order_.reserve(BOOK_ORDER_ID_TO_ORDER_MAP_INITIAL_CAPACITY);
		}

		Book() = delete;
		Book(const Book&) = delete;
		Book(Book&&) = delete;
		Book& operator=(const Book&) = delete;
		Book& operator=(Book&&) = delete;

		~Book() = default;

		void addOrder(ClientId client_id, OrderId client_order_id, TickerId ticker_id, Price price, Side side, Quantity quantity) noexcept;

		void modifyOrder(ClientId client_id, OrderId order_id, TickerId ticker_id, Price price, Side side, Quantity quantity) noexcept;

		void cancelOrder(ClientId client_id, OrderId order_id, TickerId ticker_id) noexcept;


	private:

		TickerId ticker_id_ = tickerId_INVALID;
		OrderId next_market_order_id_ = 1;
		std::map<Price, Level> bids_by_price_;
		std::map<Price, Level, std::greater<Price>> ask_by_price_;
		std::unordered_map<OrderId, Order*> order_id_to_order_;

		auto generateNewMarketOrderId() noexcept -> OrderId {
			return next_market_order_id_++;
		}

		auto checkForMatch(ClientId client_id, OrderId client_order_id, OrderId new_market_order_id, TickerId ticker_id, Price price, Side side, Quantity quantity) noexcept;

		auto match();

	};
}
#endif // !BOOK_HPP
