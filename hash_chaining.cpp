#include <iostream>
#include <cmath>
#include <string>
#include <vector>

using namespace std;

class node{

    private:
        node* prev{nullptr};
        node* next{nullptr};

        int id{0};
        int checksum{0};
        char payload[50]{0};

    public:
        node();
        ~node();
        node* getprev(){
            
            return prev;
        }
        node* getnext(){
            
            return next;
        }
        void setprev(node* p){
            prev = p;
        }
        void setnext(node* n){
            next = n;
        }
        int getid(){
            return id;
        }
        void setid(int ID);
        void setcheck(int check);
        int computecheck();
        int getcheck(){
            return checksum;
        }
        void setpayload(string pay);
        void printpayload(){
            for(int i = 0; i < 50; i++){
                //change, dont print nulls
                if(payload[i]!=0){
                    cout << payload[i] ;
                }
            }
            
        }
        bool payloadnotempty(){
            for(int i = 0; i < 50; i++){
                if(payload[i] != 0){
                    return 1;
                }
            }
            return 0;
        }

};

node::node(){
    prev = nullptr;
    next = nullptr;

    id = 0;
    checksum = 0;
}
node::~node(){

}

void node::setid(int ID){
    id = ID;
}

void node::setcheck(int check){
    checksum = check;
}
int node::computecheck(){
    int sum = 0;
    for (int i = 0; i < 50; i++) {
         sum = (sum + payload[i]) % 50;
    }
    return sum;
}

void node::setpayload(string pay){
    for(int i = 0; i < 50; i++){
        payload[i] =0;
    }
    //change but not necessary, additional conditiont
    for (size_t i = 0; i < pay.size() && i < 50; i++){
        payload[i] = pay[i];
    }

}

class slot{
    private:
        node* head{nullptr};

        
        
    public:
        slot();
        ~slot();

        void sethead(node* h);
        node* gethead();

        

};

slot::slot(){

}
slot::~slot(){
    if(head != nullptr){
        node* curr = head;
        while(curr != nullptr){
            node* next = curr->getnext();
            delete curr;
            curr = next;
        }
    }
}

void slot::sethead(node* h){
    head = h;
}
node* slot::gethead(){
    return head;
}



class Table{
    private:
        vector<slot> table;
        int mode{-1};
        int size{0};

    public:
        Table(){};
        ~Table(){};  
        
        int prim_hash(int ID){
            return ID%size;
        }
        int sec_hash(int ID){
            int h = (ID/size)%size;
            if(h%2 == 0){
                h = h + 1;
            }

            return h; 
        }
        int double_hash(int ID, int col){
            return (prim_hash(ID) + col*sec_hash(ID))%size;
        }

        void NEW(int N);
        void SEARCH(int ID);
        void ADD(int ID, string charstring);
        void DELETE(int ID);
        
        void LIST();
        void EXIT();
    


};


void Table::NEW(int N){
        mode = 1;
        size = N;
        table.clear();
        table.resize(N);
        //cout << "success" << endl;
}

void Table::SEARCH(int ID){
    if (size ==0){
        cout << "not found" << endl;
        return;
    }
    
    
    if(mode == 1){
        // chaining
        int idx = prim_hash(ID);
        node* curr = table[idx].gethead();
        while(curr != nullptr ){
            if(curr->getid() == ID){
                //cout << "found " << ID << " in " << idx << endl;
                curr->printpayload();
                cout << endl;
                return;
            }
            curr = curr->getnext();
        }
        cout << "not found" << endl;
        return;
        
    }
}

void Table::ADD(int ID, string charstring){
    
    
    if(mode == 1){

        int idx = prim_hash(ID);
        node* curr = table[idx].gethead();
        node* new_node = new node();
        new_node->setid(ID);
        
        new_node->setpayload(charstring);
        int check = new_node->computecheck();
        new_node->setcheck(check);
        while(curr!=nullptr){
            if(curr->getid() == ID){
                cout << "updated" << endl;
                curr->setpayload(charstring);
                return;
            }
            
            //at tail
            if (curr->getnext() == nullptr){
                curr->setnext(new_node);
                new_node->setprev(curr);
                new_node->setnext(nullptr);
                cout << "success" << endl;
                return;
            }
            //changed, forgot to move on
            curr = curr->getnext();
        }
        //empty chain
        table[idx].sethead(new_node);
        cout << "success" << endl;
        return;

    }
}

void Table::DELETE(int ID){
    if (size ==0){
        cout << "not found" << endl;
        return;
    }
    
   
    if(mode == 1){
        // chaining
        int idx = prim_hash(ID);
        node* curr = table[idx].gethead();
        while(curr != nullptr ){
            if(curr->getid() == ID){
                //if head
                if(curr == table[idx].gethead()){
                    table[idx].sethead(curr->getnext());
                    delete curr;
                    //change, remove extra space
                    cout << "success" << endl;
                    return;
                }
                //otherwise
                if(curr->getprev() != nullptr){
                    curr->getprev()->setnext(curr->getnext());
                }
                if(curr->getnext() != nullptr){
                    curr->getnext()->setprev(curr->getprev());
                }

                delete curr;
                //changed, remove space in output
                cout << "success" << endl;
                return;
            }
            curr = curr->getnext();
        }
        cout << "not found" << endl;
        
    }

}

void Table::LIST(){
     
    
    for(int i= 0; i < size; i++){
        node* curr = table[i].gethead();
        if(curr == nullptr){
            continue;
        }
        //changed 
        // if(!(curr->payloadnotempty()) && curr != nullptr){
        //     continue;
        // }
        cout << "slot " << i << ": ";
        while(curr!=nullptr){
            if(curr->getnext() == nullptr){
                //changed, added id
                cout << curr->getid() <<" ";
                curr->printpayload();
                cout << endl;
                break;
            }else{
                //changed
                cout << curr->getid() <<" ";
                curr->printpayload();
                cout << ", ";
            }
            curr = curr->getnext();
        }
        //cout << endl;


    }
    
    

}



// void Table::LIST(){
     
    
//     for(int i= 0; i < size; i++){
//         node* curr = table[i].gethead();
//         if(curr == nullptr){
//             continue;
//         }
//         if(!(curr->payloadnotempty()) && curr != nullptr){
//             continue;
//         }
//         cout << "slot " << i << ": ";
//         while(curr!=nullptr){
//             if(curr->getnext() == nullptr){
//                 curr->printpayload();
//                 cout << endl;
//                 break;
//             }else{
//                 curr->printpayload();
//                 cout << ", ";
//             }
//             curr = curr->getnext();
//         }
//         //cout << endl;


//     }
    
    

// }

void Table::EXIT(){

}

int main(){
    Table* table = new Table();

    int val1;
    int val2;

    std::string charstring;

    string cmd;
    
    
    

    while(cin >> cmd){
        
        if(cmd == "NEW"){
            cin >> val1 ;
            table -> NEW(val1);
            //cout << "success" << endl;
        }
        else if(cmd == "SEARCH"){
            cin >> val1;
            table->SEARCH(val1);
        }else if(cmd == "ADD"){
            cin >> val1;
            getline(cin, charstring);
            if(charstring.size() > 0 && charstring[0] == ' '){
                charstring = charstring.erase(0,1);
            }
            table->ADD(val1, charstring);
        }else if(cmd == "DELETE"){
            cin >> val1;
            
            table->DELETE(val1);
        }else if(cmd == "LIST"){
            
            table->LIST();
        }else{

            table->EXIT();
            delete table;
            table = nullptr;
            break;
        }
        
    }
    if(table != nullptr){
        delete table;
    }

    
    return 0;

}











