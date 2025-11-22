// UserModel.h
#pragma once
#include <jsoncpp/json/json.h>

#include <string>

struct UserModel {
    int id;
    std::string name;
    std::string email;
    int age;

    Json::Value toJson() const {
        Json::Value j;
        j["id"] = id;
        j["name"] = name;
        j["email"] = email;
        j["age"] = age;
        return j;
    }
};
