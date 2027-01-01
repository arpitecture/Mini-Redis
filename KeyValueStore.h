#pragma once
#include <string>
#include <unordered_map>
#include<mutex>
#include<chrono>

class KeyValueStore
{
private:
    std::unordered_map<std::string, std::string> data;
    std::unordered_map<std::string,std::chrono::steady_clock::time_point> expiresAt;
    std:: mutex mtx;

    void removeIfExpired(const std::string &key);

public:
    bool set(const std::string &key, const std::string &value);
    bool get(const std::string &key, std::string &value);
    bool del(const std::string &key);
    bool expire(const std::string &key,int seconds);

    
};