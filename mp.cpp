#include<unordered_map>
#include<iostream>
#include<sstream>
using namespace std;

int main(){
    unordered_map<string,string> mp;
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
            mp[key] = name;
            cout<<"value set successfully" << endl;
        }
        else if (command == "GET")
        {
            if( !(words>>key)){
                cerr<<"invalid"<<endl;
                continue;
            }
            if (mp.find(key) == mp.end())
                cout<< "value doesnt exist" << endl;
            else
                cout << mp[key] << endl;
        }
        else if(command=="DEL"){
            if(!(words>>key)){
                cerr<<"Invalid\n";
                continue;
            }
            if(mp.find(key)==mp.end()){
                cout<<"value doesnt exist \n";
            }else{
                mp.erase(key);
                cout<<"OK \n";
            }
        }
        else
        {
            cout << "enter a valid command please" << endl;
        }
    }
    return 0;
    
}