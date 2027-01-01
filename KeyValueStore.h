#pragma once
#include <string>
#include <unordered_map>
#include<mutex>

class KeyValueStore
{
private:
    std::unordered_map<std::string, std::string> data;
    std:: mutex mtx;

public:
    bool set(const std::string &key, const std::string &value);
    bool get(const std::string &key, std::string &value);
    bool del(const std::string &key);
};