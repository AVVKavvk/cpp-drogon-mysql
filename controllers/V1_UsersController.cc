// Users.cpp
#include "V1_UsersController.h"

#include "dbHelper.h"
#include "helper/responseHelper.h"
#include "models/UserModel.h"

using namespace v1;

std::string dbName = "drogon";

// ---------------- CREATE ----------------
void Users::createUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto json = req->getJsonObject();
    if (!json) {
        auto resp = HttpResponse::newHttpJsonResponse("Invalid JSON");
        resp->setStatusCode(k400BadRequest);
        callback(resp);
        return;
    }

    std::string name = (*json)["name"].asString();

    if (name.empty()) {
        returnMessageBadRequestError("Name is required", callback);
        return;
    }
    std::string email = (*json)["email"].asString();

    if (email.empty()) {
        returnMessageBadRequestError("Email is required", callback);
        return;
    }

    int age = (*json)["age"].asInt();

    if (age <= 0) {
        returnMessageBadRequestError("Age should be valid", callback);
        return;
    }
    auto db = drogon::app().getDbClient(MY_SQL_USERS_CLIENT);
    std::string sqlQuery = "INSERT INTO users (name, email, age) VALUES (?, ?, ?)";
    db->execSqlAsync(
        sqlQuery,
        [callback](const orm::Result& r) {
            LOG_DEBUG << "Insert executed, affected rows: " << r.affectedRows();
            Json::Value jsonMessage;
            jsonMessage["message"] = "User Created";
            auto resp = HttpResponse::newHttpJsonResponse(jsonMessage);
            resp->setStatusCode(k201Created);
            callback(resp);
            return;
        },
        [callback](const orm::DrogonDbException& e) {
            LOG_ERROR << "Error adding user to db" << e.base().what();
            auto resp = getErrorMessageResponse(e.base().what(), k500InternalServerError);
            callback(resp);
            return;
        },
        name, email, age);
}

// ---------------- READ ONE ----------------
void Users::getUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, int userId) {
    if (!userId || userId <= 0) {
        returnMessageBadRequestError("UserId is required", callback);
        return;
    }
    std::string sqlQuery = "SELECT * FROM users WHERE id=?";

    auto db = drogon::app().getDbClient(MY_SQL_USERS_CLIENT);

    db->execSqlAsync(
        sqlQuery,
        [callback](const orm::Result& r) {
            LOG_DEBUG << "getting executed, affected rows: " << r.affectedRows();
            if (r.size() <= 0) {
                auto resp = returnMessageNotFoundError("User not found");
                callback(resp);
                return;
            }
            UserModel u;
            auto row = r[0];
            LOG_INFO << "user id: " << row["id"].as<int>() << " name: " << row["name"].as<std::string>()
                     << " email: " << row["email"].as<std::string>() << " age: " << row["age"].as<int>() << "" << "\n";
            u.id = row["id"].as<int>();
            u.name = row["name"].as<std::string>();
            u.email = row["email"].as<std::string>();
            u.age = row["age"].as<int>();
            auto resp = getSuccessMessageResponse("User found", k200OK, u.toJson());
            callback(resp);
            return;
        },
        [callback](const orm::DrogonDbException& e) {
            LOG_ERROR << "Error getting user to db" << e.base().what();
            auto resp = getErrorMessageResponse(e.base().what(), k500InternalServerError);
            callback(resp);
            return;
        },
        userId);
}

// ---------------- UPDATE ----------------
void Users::updateUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, int userId) {
    if (!userId || userId <= 0) {
        returnMessageBadRequestError("UserId is required", callback);
        return;
    }

    auto json = req->getJsonObject();
    if (!json) {
        auto resp = HttpResponse::newHttpJsonResponse("Invalid JSON");
        resp->setStatusCode(k400BadRequest);
        callback(resp);
        return;
    }

    std::string name = json->get("name", "").asString();

    std::string email = json->get("email", "").asString();
    int age = json->get("age", 0).asInt();

    auto db = drogon::app().getDbClient(MY_SQL_USERS_CLIENT);
    std::string sqlQuery = "UPDATE users SET name = ?, email = ?, age = ? WHERE id = ?";
    db->execSqlAsync(
        sqlQuery,
        [callback](const orm::Result& r) {
            LOG_DEBUG << "Update executed, affected rows: " << r.affectedRows();
            auto resp = getSuccessMessageResponse("User updated", k200OK);
            callback(resp);
            return;
        },
        [callback](const orm::DrogonDbException& e) {
            LOG_ERROR << "Error updating user to db" << e.base().what();
            auto resp = getErrorMessageResponse(e.base().what(), k500InternalServerError);
            callback(resp);
            return;
        },
        name, email, age, userId);
}

// ---------------- DELETE ----------------
void Users::deleteUser(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback, int userId) {
    if (!userId || userId <= 0) {
        returnMessageBadRequestError("UserId is required", callback);
        return;
    }

    std::string sqlQuery = "DELETE FROM users WHERE id = ?";
    auto db = drogon::app().getDbClient(MY_SQL_USERS_CLIENT);

    db->execSqlAsync(
        sqlQuery,
        [callback](const orm::Result& r) {
            LOG_DEBUG << "Delete executed, affected rows: " << r.affectedRows();
            auto resp = getSuccessMessageResponse("User deleted", k200OK);
            callback(resp);
            return;
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            LOG_ERROR << "Error deleting user to db" << e.base().what();
            auto resp = getErrorMessageResponse(e.base().what(), k500InternalServerError);
            callback(resp);
            return;
        },
        userId);
}

// ---------------- GET ALL ----------------
void Users::getAllUsers(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback) {
    auto db = drogon::app().getDbClient(MY_SQL_USERS_CLIENT);

    std::string sqlQuery = "SELECT * FROM users";
    db->execSqlAsync(
        sqlQuery,
        [callback](const orm::Result& r) {
            Json::Value arr(Json::arrayValue);

            for (auto row : r) {
                UserModel u;
                u.id = row["id"].as<int>();
                u.name = row["name"].as<std::string>();
                u.email = row["email"].as<std::string>();
                u.age = row["age"].as<int>();
                arr.append(u.toJson());
            }

            auto resp = getSuccessMessageResponse("Users found", k200OK, arr);
            callback(resp);
            return;
        },
        [callback](const drogon::orm::DrogonDbException& e) {
            auto resp = getErrorMessageResponse(e.base().what(), k500InternalServerError);
            callback(resp);
            return;
        });
}
