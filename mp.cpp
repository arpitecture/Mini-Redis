#include<unordered_map>
#include<iostream>
#include<sstream>
using namespace std;

class KeyValueStore{
private:
    unordered_map<string,string> data;
public:
    bool set(const string& key,const string& value){
        data[key]=value;
        return true;
    }
    bool get(const string& key , string& value){
        if(data.find(key)==data.end()){ //vlaue doesnt exist , return false
            return false;
        }
        value=data[key];
        return true;
    }
    bool del(const string& key){
        if(data.find(key)==data.end())return false;
        data.erase(key);
        return true;
    }
};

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