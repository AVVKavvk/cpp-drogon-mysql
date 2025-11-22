
#include <drogon/drogon.h>
void returnMessageBadRequestError(const std::string message,
                                  std::function<void(const drogon::HttpResponsePtr&)>& callback) {
    Json::Value err;
    err["message"] = message;
    auto resp = drogon::HttpResponse::newHttpJsonResponse(err);
    resp->setStatusCode(drogon::k400BadRequest);
    callback(resp);
    return;
}

drogon::HttpResponsePtr returnMessageNotFoundError(const std::string message) {
    Json::Value err;
    err["message"] = message;
    auto resp = drogon::HttpResponse::newHttpJsonResponse(err);
    resp->setStatusCode(drogon::k404NotFound);

    return resp;
}

drogon::HttpResponsePtr getErrorMessageResponse(std::string message, drogon::HttpStatusCode statusCode) {
    Json::Value err;
    err["message"] = message;
    auto resp = drogon::HttpResponse::newHttpJsonResponse(err);
    resp->setStatusCode(statusCode);
    return resp;
}

drogon::HttpResponsePtr getSuccessMessageResponse(const std::string& message, drogon::HttpStatusCode statusCode,
                                                  const Json::Value& data = Json::nullValue) {
    Json::Value jsonMessage;
    jsonMessage["message"] = message;
    jsonMessage["data"] = data;
    auto resp = drogon::HttpResponse::newHttpJsonResponse(jsonMessage);
    resp->setStatusCode(statusCode);

    return resp;
};