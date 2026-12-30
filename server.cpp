#include<iostream>
#include<string>
#include<sys/socket.h>
#include<netinet/in.h>
#include<unistd.h>

int main(){
    int server_fd=socket(AF_INET,SOCK_STREAM,0);

    int opt=1;
    setsockopt(server_fd,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
    address.sin_port=htons(6379);

    if(bind(server_fd,(sockaddr*)&address, sizeof(address)) < 0 ){
        perror("bind failed");
        return 1;
    }
    listen(server_fd,5);
    std::cout<<"waiting on port 6379...."<<std::endl;

    int client_fd=accept(server_fd,nullptr,nullptr);
    std::cout<<"client connected!"<<std::endl;

    char buffer[1024];
    ssize_t n =recv(client_fd, buffer,sizeof(buffer),0);
    while(n>0){
        std::string msg(buffer, n);
        std::cout << "Received: " << msg;
        send(client_fd, msg.c_str(), msg.size(), 0);
        n = recv(client_fd, buffer, sizeof(buffer), 0);
    }

    close(client_fd);
    close(server_fd);
}