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
		std::map<Price, Level, std::greater<Price>> bids_by_price_;
		std::map<Price, Level> ask_by_price_;
		std::unordered_map<OrderId, Order*> order_id_to_order_;

		auto generateNewMarketOrderId() noexcept -> OrderId {
			return next_market_order_id_++;
		}

		auto checkForMatch(ClientId client_id, OrderId client_order_id, OrderId new_market_order_id, TickerId ticker_id, Price price, Side side, Quantity quantity) noexcept;

		template<typename TradeCallback>
		void match(TradeCallback callback)
		{
			while (true)
			{
				if (bids_by_price_.empty() || ask_by_price_.empty())[[unlikely]]
					break;
				
				auto best_bid_it = bids_by_price_.begin();
				auto best_ask_it = ask_by_price_.begin();

				Price best_bid = best_bid_it->first;
				Price best_ask = best_ask_it->first;
				
				// This is the case of no overlap of orders
				if (best_bid < best_ask)
					break;

				Level& bid_level = best_bid_it->second;
				Level& ask_level = best_ask_it->second;
				Order* bid_order = bid_level.first_order_;
				Order* ask_order = ask_level.first_order_;

				if (!bid_order || !ask_order)
				{
					if (!bid_order)
						bids_by_price_.erase(best_bid_it);
					if (!ask_order)
						ask_by_price_.erase(best_ask_it);
					continue;
				}


			}
		}

	};
}
#endif // !BOOK_HPP
