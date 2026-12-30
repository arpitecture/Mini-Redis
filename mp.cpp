#include<unordered_map>
#include<iostream>
#include<sstream>
#include"KeyValueStore.h"
using namespace std;

int main(){
    KeyValueStore store;
    cout << "Enter command , type EXIT to quit" << endl;

    string line;
    for(cout << "> "; getline(cin, line); cout << "> ")
    {

        if(line == "EXIT")
            break;
        istringstream words(line);
        string command, key, name;
        words >> command;

        if (command == "SET")
        {
            if(!(words>>key>>name)){
                cerr << "Error: Failed to process data.\n";
                continue;
            }
            if(store.set(key,name)){
                cout<<"OK"<<endl;
            };
        }
        else if (command == "GET"){
            if( !(words>>key)){
                cerr<<"invalid"<<endl;
                continue;
            }
            string value;
            if(store.get(key,value)){
                cout << value << endl;
            }else{
                cout<<"val doesnt exist\n";
            }
            
        }
        else if(command=="DEL"){
            if(!(words>>key)){
                cerr<<"Invalid\n";
                continue;
            }
            if(store.del(key)){
                cout<<"ok"<<endl;
            }else{
                cerr<<"value not found"<<endl;
            }
        }
        else{
            cout << "enter a valid command please" << endl;
        }
    }
    return 0;
    
}