#include "nlamonta_p0.h"
#include <iostream>
using namespace std;

int main(){

    map* mp = new map();

    string cmd;
    double val;
    int val1;
    int val2;
    char val3;

    while(cin >> cmd){
        
        if(cmd == "CREATE"){
            cin >> val1 >> val2;
            mp -> CREATE(val1, val2);
            //cout << "success" << endl;
        }
        else if(cmd == "POINT"){
            cin >> val3 >> val1 >> val2;
            mp->POINT(val3, val1, val2);
        }else if(cmd == "MOVE"){
            cin >> val1 >> val2;
            mp->MOVE(val1, val2);
        }else if(cmd == "CLEAR"){
            mp->CLEAR();
        }else if(cmd == "UPDATE"){
            cin >> val;
            mp->UPDATE(val);
        }else{

            mp->EXIT();
            delete mp;
            mp = nullptr;
            break;
        }
        
    }

    delete mp;
    mp = nullptr;
    return 0;

}