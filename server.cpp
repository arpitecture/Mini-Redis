#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <sstream>
#include<thread>
#include<functional>
#include "KeyValueStore.h"

std::string handleCommand(const std::string &line, KeyValueStore &store)
{
    std::istringstream words(line);
    std::string command, key, value;
    words >> command;

    if (command == "SET")
    {
        if (!(words >> key >> value))
        {
            return "nil\n";
        }
        if (store.set(key, value))
        {
            return "OK\n";
        }
    }
    else if (command == "GET")
    {
        if (!(words >> key))
        {
            return "nil\n";
        }
        std::string value;
        if (store.get(key, value))
        {
            return value + "\n";
        }
        else
        {
            return "nil\n";
        }
    }
    else if (command == "DEL")
    {
        if (!(words >> key))
        {
            return "nil\n";
        }
        if (store.del(key))
        {
            return "OK\n";
        }
        else
        {
            return "nil\n";
        }
    }
    else if(command=="EXPIRE"){
        int seconds;
        if (!(words >> key >>seconds))
        {
            return "ERR usage: EXPIRE key seconds\n";
        }
        
        if(store.expire(key,seconds)){
            return "OK\n";
        }
        return "nil\n";
    }
    return "ERR unknown command\n";
}

void handleClient(int client_fd,KeyValueStore& store){
    char buffer[1024];
    ssize_t n = recv(client_fd, buffer, sizeof(buffer), 0);
    std::string pending;

    while (n > 0)
    {
        pending.append(buffer, n);
        size_t pos;

        while ((pos = pending.find('\n')) != std::string::npos)
        {
            std::string line = pending.substr(0, pos);
            pending.erase(0, pos + 1);
            std::cout << "Received: " << line << std::endl;
            std::string reply = handleCommand(line, store);
            send(client_fd, reply.c_str(), reply.size(), 0);
        }

        n = recv(client_fd, buffer, sizeof(buffer), 0);
    }

    close(client_fd);
}

int main()
{
    int server_fd = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port = htons(6379);

    if (bind(server_fd, (sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("bind failed");
        return 1;
    }
    listen(server_fd, SOMAXCONN);
    std::cout << "waiting on port 6379...." << std::endl;

    KeyValueStore store;
    int clientCount=1;
    while(true){
        int client_fd = accept(server_fd, nullptr, nullptr);
        if (client_fd < 0)
        {
            perror("accept failed");
            continue;
        }
        std::cout << "client " << clientCount++ <<" connected!"<< std::endl;

        std::thread t(handleClient,client_fd,std::ref(store));
        t.detach(); 
    }
    
}