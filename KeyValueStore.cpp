#include"KeyValueStore.h"

bool KeyValueStore::set(const std::string& key,const std::string& value){
    std::lock_guard<std::mutex> lock(mtx);
    data[key]=value;
    return true;
}

bool KeyValueStore::get(const std::string& key,std::string& value){
    std::lock_guard<std::mutex> lock(mtx);
    if (data.find(key) == data.end())
    { // vlaue doesnt exist , return false
        return false;
    }
    value = data[key];
    return true;
}
bool KeyValueStore::del(const std::string& key){
    std::lock_guard<std::mutex> lock(mtx);
    if (data.find(key) == data.end())
        return false;
    data.erase(key);
    return true;
}