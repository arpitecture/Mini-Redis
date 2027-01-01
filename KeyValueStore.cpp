#include"KeyValueStore.h"

bool KeyValueStore::set(const std::string& key,const std::string& value){
    std::lock_guard<std::mutex> lock(mtx);
    removeIfExpired(key);

    data[key]=value;
    expiresAt.erase(key);
    return true;
}

bool KeyValueStore::get(const std::string& key,std::string& value){
    std::lock_guard<std::mutex> lock(mtx);
    removeIfExpired(key);
    if (data.find(key) == data.end())
    { // vlaue doesnt exist , return false
        return false;
    }
    value = data[key];
    return true;
}
bool KeyValueStore::del(const std::string& key){
    std::lock_guard<std::mutex> lock(mtx);
    removeIfExpired(key);
    if (data.find(key) == data.end())
        return false;
    data.erase(key);
    expiresAt.erase(key);
    return true;
}
bool KeyValueStore::expire(const std::string& key,int seconds){
    std::lock_guard<std::mutex> lock(mtx);
    removeIfExpired(key);
    if(data.find(key)==data.end())return false;
    expiresAt[key] = std::chrono::steady_clock::now() + std::chrono::seconds(seconds);
    return true;

}
//expiresAt->hashmap
//removeIfExpired->helper function
//expiry->setting the expiry of a data element
void KeyValueStore::removeIfExpired(const std::string& key){
    auto it=expiresAt.find(key);
    if (it == expiresAt.end())
        return;
    if((it->second)<=std::chrono::steady_clock::now()){
        expiresAt.erase(key);
        data.erase(key);
        return;
    }
    return;

}