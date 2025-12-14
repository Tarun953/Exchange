#ifndef EXHANGE_CLIENT_REQUEST_HPP
#define EXHANGE_CLIENT_REQUEST_HPP

#include "Common/types.hpp"
#include <string>
#include <sstream>

using namespace Common;

namespace OrderServer
{
#pragma pack(push, 1)
	/*
	* @brief: Basically this is a class enum denoting whether the new request which we get from client is of which type.
	*/
	enum class ClientRequestType : uint8_t {
		INVALID = 0,
		NEW = 1,
		MODIFY = 2,
		CANCEL = 3
	};
	inline std::string clientRequestTypeToString(const ClientRequestType type)
	{
		switch (type) {
		case ClientRequestType::INVALID:
			return "INVALID";
		case ClientRequestType::NEW:
			return "NEW";
		case ClientRequestType::MODIFY:
			return "MODIFY";
		case ClientRequestType::CANCEL:
			return "CANCEL";
		}
	}

	/*
	* @brief: Actual struct in which we will be getting the client request
	*/
	class ClientRequest
	{
	public:
		ClientRequestType type_ = ClientRequestType::INVALID;

		ClientId client_id_ = clientId_INVALID;
		TickerId ticker_id_ = tickerId_INVALID;
		OrderId order_id_ = orderId_INVALID;
		Side side_ = Side::INVALID;
		Price price_ = price_INVALID;
		Quantity quantity_ = quantity_INVALID;

		std::string toString() const {
			std::stringstream ss{};
			ss << "ClientRequest "
				<< "[type: " << clientRequestTypeToString(type_)
				<< " client: " << clientIdToString(client_id_)
				<< " ticker: " << tickerIdToString(ticker_id_)
				<< " orderId: " << orderIdToString(order_id_)
				<< " side: " << sideToString(side_)
				<< " price: " << priceToString(price_)
				<< " quantity: " << quantityToString(quantity_)
				<< "]";
			return ss.str();
		}
	};
#pragma pop
}
#endif