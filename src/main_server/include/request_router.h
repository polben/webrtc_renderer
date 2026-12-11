#pragma once

#include <boost/beast.hpp>

namespace beast = boost::beast;

class RequestRouter {
public:
    RequestRouter();

    void route(const beast::http::request<beast::http::string_body>& request);

};