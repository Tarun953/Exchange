#ifndef EXHANGE_CLIENT_RESPONSE_HPP
#define EXHANGE_CLIENT_RESPONSE_HPP

#include "Common/types.hpp"
#include <string>
#include <sstream>

using namespace Common;

namespace OrderServer {

#pragma pack(push,1)

	/*
	* @brief: This is basically the response type the user will get from the exchange through the TCP connection
	*/
	enum class ClientResponseType : uint8_t {
		INVALID = 0,
		ACCEPTED = 1,
		CANCELLED = 2,
		FILLED = 3,
		MODIFIED = 4,
		CANCEL_MODIFIED = 5
	};
	inline std::string clientResponseTypeToString(const ClientResponseType type) const {
		switch (type)
		{
		case ClientResponseType::INVALID:
			return "INVALID";
		case ClientResponseType::ACCEPTED:
			return "ACCEPTED";
		case ClientResponseType::CANCELLED:
			return "CANCELLED";
		case ClientResponseType::FILLED:
			return "FILLED";
		case ClientResponseType::MODIFIED:
			return "MODIFIED";
		case ClientResponseType::CANCEL_MODIFIED:
			return "CANCEL_MODIFIED";
		}
		return "UNKNOWN";
	}

	class ClientResponse
	{
	public:
		ClientResponseType type_ = ClientResponseType::INVALID;

		ClientId client_id_ = clientId_INVALID;
		TickerId ticker_id_ = tickerId_INVALID;
		OrderId client_order_id_ = orderId_INVALID;
		OrderId market_order_id_ = orderId_INVALID;
		Price price_ = price_INVALID;
		Side side_ = Side::INVALID;
		Quantity exec_qty_ = quantity_INVALID;

		std::string toString() const {
			std::stringstream ss;
			ss << "ClientResponse "
				<< "[type: " << clientResponseTypeToString(type_)
				<< " client: " << clientIdToString(client_id_)
				<< " ticker: " << tickerIdToString(ticker_id_)
				<< " orderId: " << orderIdToString(client_order_id_)
				<< " marketOrderId: " << orderIdToString(market_order_id_)
				<< " side: " << sideToString(side_)
				<< " price: " << priceToString(price_)
				<< " execQty: " << quantityToString(quantity_)
				<< "]";
			return ss.str();
		}
	};
#pragma pop
}

#endif // !EXHANGE_CLIENT_RESPONSE_HPP
