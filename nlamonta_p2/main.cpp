#include "nlamonta_p2.h"
#include <iostream>
using namespace std;
#include <cmath>
#include <vector>
#include <string>

int main(){

    HashTable* Table = new HashTable();

    int val1;
    int val2;

    std::string charstring;

    string cmd;
    
    
    

    while(cin >> cmd){
        
        if(cmd == "NEW"){
            cin >> val1 >> val2;
            Table -> NEW(val1, val2);
            //cout << "success" << endl;
        }
        else if(cmd == "SEARCH"){
            cin >> val1;
            Table->SEARCH(val1);
        }else if(cmd == "STORE"){
            cin >> val1;
            getline(cin, charstring, '!');
            if(charstring.size() > 0 && charstring[0] == ' '){
                charstring = charstring.erase(0,1);
            }
            Table->STORE(val1, charstring);
        }else if(cmd == "DELETE"){
            cin >> val1;
            
            Table->DELETE(val1);
        }else if(cmd == "CORRUPT"){
            cin >> val1;
            getline(cin, charstring, '!');
            if(charstring.size() > 0 && charstring[0] == ' '){
                charstring = charstring.erase(0,1);
            }
            Table->CORRUPT(val1, charstring);
        }else if(cmd == "VALIDATE"){
            cin >> val1;
            Table->VALIDATE(val1);
        }else if(cmd == "PRINT"){
            cin >> val1;
            Table->PRINT(val1);
        }else{

            Table->EXIT();
            delete Table;
            Table = nullptr;
            break;
        }
        
    }

    // delete cpu;
    // cpu = nullptr;
    return 0;

}