#pragma once

#include <drogon/drogon.h>

drogon::HttpResponsePtr returnMessageNotFoundError(const std::string message);
void returnMessageBadRequestError(const std::string message,
                                  std::function<void(const drogon::HttpResponsePtr&)>& callback);

drogon::HttpResponsePtr getErrorMessageResponse(std::string message, drogon::HttpStatusCode statusCode);

drogon::HttpResponsePtr getSuccessMessageResponse(const std::string& message, drogon::HttpStatusCode statusCode,
                                                  const Json::Value& data = Json::nullValue);