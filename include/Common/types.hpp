#ifndef COMMON_TYPES_HPP
#define COMMON_TYPES_HPP

#include <cstdint>
#include <string>
#include <limits>

namespace Common {

	/*
	* @brief: creating an alias OrderId for the uint64_t to be used as orderId
	*/
	typedef std::uint64_t OrderId;
	constexpr OrderId orderId_INVALID = std::numeric_limits<OrderId>::max();

	inline std::string orderIdToString(const OrderId& orderId) {
		if (orderId == orderId_INVALID) [[unlikely]]
		{
			return "INVALID";
		}

		return std::to_string(orderId);
	}

	/*
	* @brief: creating an alias TickerId for the uint32_t to be used as tickerId (ticker is basically the token number for an instrument)
	*/
	typedef std::uint32_t TickerId;
	constexpr TickerId tickerId_INVALID = std::numeric_limits<TickerId>::max();

	inline std::string tickerIdToString(const TickerId& tickerId) {
		if (tickerId == tickerId_INVALID) [[unlikely]]
		{
			return "INVALID";
		}

		return std::to_string(tickerId);
	}

	/*
	* @brief: creating an alias ClientId for the uint32_t to be used as clientId (ClientId is the unique code assigned to each of the firms/traders from the exchange)
	*/
	typedef std::uint32_t ClientId;
	constexpr ClientId clientId_INVALID = std::numeric_limits<ClientId>::max();

	inline std::string clientIdToString(const ClientId& clientId) {
		if (clientId == clientId_INVALID) [[unlikely]]
		{
			return "INVALID";
		}

		return std::to_string(clientId);
	}

	/*
	* @brief: creating an alias Price for the uint64_t to be used as price for an order
	*/
	typedef std::uint64_t Price;
	constexpr Price price_INVALID = std::numeric_limits<Price>::max();

	inline std::string priceToString(const Price& price) {
		if (price == price_INVALID) [[unlikely]]
		{
			return "INVALID";
		}

		return std::to_string(price);
	}

	/*
	* @brief: creating an alias Quantity for the uint32_t to be used as quantity for an order
	*/
	typedef std::uint32_t Quantity;
	constexpr Quantity quantity_INVALID = std::numeric_limits<Quantity>::max();

	inline std::string quantityToString(const Quantity& quantity) {
		if (quantity == quantity_INVALID) [[unlikely]]
		{
			return "INVALID";
		}

		return std::to_string(quantity);
	}

	/*
	* @brief: creating an alias Priority for the uint64_t to be used as priority of an order in the queue at the level.
	*/
	typedef std::uint64_t Priority;
	constexpr Priority priority_INVALID = std::numeric_limits<Priority>::max();

	inline std::string priorityToString(const Priority& priority) {
		if (priority == priority_INVALID) [[unlikely]]
		{
			return "INVALID";
		}

		return std::to_string(priority);
	}

	/*
	* @brief: creating an enum class SIDE to be used as side of an order. Side represents whether it is a buy order or a sell order.
	*/
	enum class Side : std::int8_t {
		INVALID = 0,
		BID = 1,
		ASK = -1
	};
	inline std::string sideToString(const Side side) {
		switch (side) {
		case Side::INVALID:
			return "INVALID";
		case Side::BID:
			return "BUY";
		case Side::ASK:
			return "SELL";
		}
		return "UNKNOWN";
	}
}

#endif // !COMMON_TYPES_HPP
