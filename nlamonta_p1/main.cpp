#include "nlamonta_p1.h"
#include <iostream>
using namespace std;

int main(){

    CPU* cpu = new CPU();

    string cmd;
    
    int val1;
    

    while(cin >> cmd){
        
        if(cmd == "ON"){
            cin >> val1;
            cpu -> ON(val1);
            //cout << "success" << endl;
        }
        else if(cmd == "SPAWN"){
            cin >> val1;
            cpu->SPAWN(val1);
        }else if(cmd == "RUN"){
            cin >> val1;
            cpu->RUN(val1);
        }else if(cmd == "SLEEP"){
            cin >> val1;
            cpu->SLEEP(val1);
        }else if(cmd == "SHUTDOWN"){
            cpu->SHUTDOWN();
        }else if(cmd == "SIZE"){
            cin >> val1;
            cpu->SIZE(val1);
        }else if(cmd == "CAPACITY"){
            cin >> val1;
            cpu->CAPACITY(val1);
        }else{

            cpu->EXIT();
            delete cpu;
            cpu = nullptr;
            break;
        }
        
    }

    // delete cpu;
    // cpu = nullptr;
    return 0;

}