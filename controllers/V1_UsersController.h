#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

namespace v1 {
class Users : public drogon::HttpController<Users> {
   public:
    METHOD_LIST_BEGIN
    METHOD_ADD(Users::createUser, "", drogon::Post);
    METHOD_ADD(Users::getUser, "/{1}", drogon::Get);
    METHOD_ADD(Users::updateUser, "/{1}", drogon::Put);
    METHOD_ADD(Users::deleteUser, "/{1}", drogon::Delete);
    METHOD_ADD(Users::getAllUsers, "", drogon::Get);

    METHOD_LIST_END
    // your declaration of processing function maybe like this:
    // void get(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback, int p1, std::string
    // p2); void your_method_name(const HttpRequestPtr& req, std::function<void (const HttpResponsePtr &)> &&callback,
    // double p1, int p2);
    void createUser(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);

    void getUser(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback,
                 int userId);

    void updateUser(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback,
                    int userId);

    void deleteUser(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback,
                    int userId);

    void getAllUsers(const drogon::HttpRequestPtr& req, std::function<void(const drogon::HttpResponsePtr&)>&& callback);
};
}  // namespace v1
