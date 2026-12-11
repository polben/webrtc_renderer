#include "request_router.h"

RequestRouter::RequestRouter() {


};

void RequestRouter::route(const beast::http::request<beast::http::string_body>& request){
    (void) request;
}
