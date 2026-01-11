#include "nlamonta_p4.h"
#include <iostream>
#include <sstream> 



int main() {
    Graph graph;

    std::string cmd;
    while (std::cin >> cmd) {

        try {
            if(cmd == "LOAD"){
            string val1;
            string val2;
            cin >> val1 >> val2;
            graph.LOAD(val1, val2);
            //cout << "success" << endl;
        }
        else if(cmd == "RELATIONSHIP"){
            string val1;
            string val2;
            string val3;
            double val4;
            cin >> val1 >> val2 >> val3 >> val4;
            graph.RELATIONSHIP(val1,val2,val3,val4);
        }else if(cmd == "ENTITY"){
            string val1;
            string val2;
            string val3;
            cin >> val1 >> val2 >> val3;
            graph.ENTITY(val1, val2, val3);
        }else if(cmd == "PRINT"){
            string val1;
            cin >> val1;
            graph.PRINT(val1);
        }else if(cmd == "DELETE"){
            string val1;
            cin >> val1;
            graph.DELETE(val1);
        }else if(cmd == "PATH"){
            string val1;
            string val2;
            cin >> val1>> val2;
            graph.PATH(val1, val2);
        }else if(cmd == "FINDALL"){
            string val1;
            string val2;
            cin >> val1 >> val2;
            graph.FINDALL(val1, val2);
        }else if(cmd == "HIGHEST"){
            
            graph.HIGHEST();
        }else{
            break;
        }
            // other commands: PRINT, LOAD, EMPTY, SIZE, CLEAR, EXIT...
        }
        catch (illegal_exception&) {
            std::cout << "illegal argument" << std::endl;
            // continue loop normally — do NOT exit program
        }
    }
}