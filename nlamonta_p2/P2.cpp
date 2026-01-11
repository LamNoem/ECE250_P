#include "nlamonta_p2.h"
#include <iostream>
using namespace std;
#include <cmath>
#include <vector>


//node function definitions
//node default constructor
//everything initialized to 0 or null
Node::Node(){
    id = 0;
    checksum = 0;
    next = nullptr;
    prev = nullptr;

    for (int i = 0; i < 500; i++){
        payload[i] = 0;
    }
}
//no dynamically allocated memory or pointers inside the node
Node::~Node(){

}


//pointer getters
Node* Node::getnext(){
    return next;
}

Node* Node::getprev(){
    return prev;
}
//setters
void Node::setnext(Node* new_next){
    next = new_next;
}

void Node::setprev(Node* new_prev){
    prev = new_prev;
}

void Node::setid(unsigned int new_id){
    id = new_id;
}

// set payload
void Node::setpayload(const std::string& charstring){
    //write everything to 0 first
    for(int i = 0; i < 500; i++){
        payload[i] = 0;
    }
    //write everything but not the '!'
    for (int i = 0; (i < 500)&&( i< static_cast<int>(charstring.size()) ); i++){
        if(charstring[i] == '!'){
            
            break;
        }
        payload[i] = charstring[i];
    }
}
//sum the values in payload
unsigned int Node::compute_checksum(){
    unsigned int sum = 0;
    for (int i = 0; i < 500; i++){
        sum += static_cast<unsigned char>(payload[i]);
    }
    
    return sum%500;
}
//set checksum
void Node::setchecksum(int new_checksum){
    checksum = new_checksum;
}
//more getters
unsigned int Node::getid(){
    return id;
}

const char* Node::getPayload() const{
    return payload;
}

int Node::getchecksum(){
    return checksum;
}



//slot function definitions

//constructor
// set everything to 0, or null, state = -1 means empty
Slot::Slot(){
    id = 0;
    checksum = 0;
    state = -1;
    head = nullptr;
    
    for (int i = 0; i < 500; i++){
        payload[i] = 0;
    }
}

// slot destructor
//if chaining, linked list needs to be deallocated
Slot::~Slot(){
    if(head != nullptr){
        Node* curr = head;

        while(curr != nullptr){
            Node* next = curr->getnext();
            delete curr;
            curr = nullptr;
            curr = next;
        }
    }
}

//set payload in slot for open adressing, instead of in node
void Slot::setPayload(const std::string& charstring){
    for(int i = 0; i < 500; i++){
        payload[i] = 0;
    }
    for (int i = 0; (i < 500)&&( i< static_cast<int>(charstring.size()) ); i++){
        if(charstring[i] == '!'){
            
            break;
        }
        payload[i] = charstring[i];
    }
}

void Slot::setChecksum(int new_checksum){
    checksum = new_checksum;
}

unsigned int Slot::compute_checksum(){
    unsigned int sum = 0;
    for (int i = 0; i < 500; i++){
        sum += static_cast<unsigned char>(payload[i]);
    }
    return sum%500;
}

void Slot::setID(unsigned int new_id){
    id = new_id;
}

void Slot::setState(int new_state){
    state = new_state;
}

int Slot::getState(){
    return state;
}

unsigned int Slot::getID(){
    return id;
}

// int Slot::getState(){
//     return state;
// }

int Slot::getChecksum(){
    return checksum;
}

const char* Slot::getPayload() const{
    return payload;
}

Node* Slot::getHead(){
    return head;
}
// Node* Slot::getTail(){
//     return tail;
// }

void Slot::setHead(Node* new_head){
    head = new_head;
}
// void Slot::setTail(Node* new_tail){
//     tail = new_tail;
// }

//hash table function definitions

//default 0 items stored, size 0, undefined mode
HashTable::HashTable(){
    size = 0;
    num_stored = 0;
    mode = -1;
}
HashTable::~HashTable(){
    //vector will automatically deallocate
}

//define hash functions per specs
int HashTable::prim_hash(unsigned int id){
    return id % size;
}

//double hashing for open addressing
int HashTable::sec_hash(unsigned int id){
    int h = (id/size)%size;
    if (h % 2 == 0){
        h += 1;
    }
    return h;
}
int HashTable::double_hash( unsigned int id, int col){
    return (prim_hash(id) + col*sec_hash(id))%size;
}

//assign size and mode to hastable
void HashTable::NEW( int N, int T){
    size = N;
    mode = T;
    table.clear();
    table.resize(N);
    num_stored = 0;

    cout << "success" << endl;
}

//similar to search but returns 1 if ID is found
//for open addressing: worst case run time is O(size of hash table), expected run time is O(average number of collisions)
//for chaining: worst case is O(1) + O(IDs stored), average run time = O(1) + O(load factor)
//where load factor is number of IDs/size , if number of IDs = O(size), then O(load factor) = O(1)
// average is O(1), when number of items is linearly proportional to size of hash table.
int HashTable::find(unsigned int ID){
    if (mode == 0) { // open addressing
        int col = 0;
        while (col < size) {
            int idx = double_hash(ID, col);
            int state = table[idx].getState();

            if (state == -1) {        // empty: stop probing
                break;
            } else if (state == 1) {  // deleted: skip
                col=col+1;
                continue;
            } else if (table[idx].getID() == ID) {
                return 1;
            }

            col = col+1;
        }
    
    } else if (mode == 1){
        //chaining search
        //compute first hash functio
        int idx = prim_hash(ID);
        //walk along linked list looking for key
        Node* curr = table[idx].getHead();
        while (curr != nullptr){
            if(curr->getid() == ID){
                //cout << "found " << curr->getid() << " in " << idx << endl;
                return 1;
            }
            curr = curr->getnext();
        }
    } 

    //cout << "not found" << endl;
    return 0;


}
//similar to find() except outputs expected text, and is a void function
void HashTable::SEARCH(unsigned int ID){
    if (mode == 0){
        //open addressing search
        int col = 0;
        while(col<size){
            int idx = double_hash(ID, col);
            //deleted slot found, move to next possible index
            if(table[idx].getState()==1){
                col = col + 1;
                continue;
            }
            //found an empty slot, therefore ID will not be found past it.
            if(table[idx].getState() == -1){
                break;
            }
            //ID found
            if (table[idx].getID() == ID){
                cout << "found "<< table[idx].getID() << " in " << idx << endl;
                return ;
            }
            
            col = col + 1;
        }
    } else if (mode == 1){
        //chaining search
        //primary hash, then walk along linked list
        int idx = prim_hash(ID);
        Node* curr = table[idx].getHead();
        while (curr != nullptr){
            //will not find node, since chain sorted
            if(curr->getid() > ID){
                break;
            }
            if(curr->getid() == ID){
                cout << "found " << curr->getid() << " in " << idx << endl;
                return ;
            }
            curr = curr->getnext();
        }
    }

    cout << "not found" << endl;
    return ;

}

//insert into hastable
//Open addressing, worst case runtime: O(size of hashtable)
//average run time: O(1) (from find()) + O(average number of collisions)
//chaining worst case runtime: O(hash) + O(number of IDs) = O(1) + O(IDs)
//average runtime: O(1) (from find()) + O(load factor) 
//where load factor is number of IDs/size , if number of IDs = O(size), then O(load factor) = O(1)
// average is O(1), when number of items is linearly proportional to size of hash table.
void HashTable::STORE(unsigned int ID, const string& charstring){
    if (mode == 0){
        //open addressing store
        //no space
        if (size == 0){
            cout << "failure" << endl;
            return;
        }
        //full
        if(num_stored >= size){
            cout << "failure" << endl;
            return;
        }
        //ID already exists
        //O(1) average run time
        if(find(ID) == 1){
            cout << "failure" << endl;
            return;
        }
        //compute hash until no spots
        int col = 0;
        while (col < size){
            int idx = double_hash(ID, col);
            //empty or deleted slot
            if(table[idx].getState() == 1 ||table[idx].getState() == -1){
                //set new id, payload, and checksum
                table[idx].setID(ID);
                table[idx].setPayload(charstring);
                unsigned int checksum = table[idx].compute_checksum();
                table[idx].setChecksum(checksum);
                //increase num stored
                num_stored = num_stored + 1;
                cout << "success" << endl;
                //slot occupied
                table[idx].setState(0);
                return;
            }
            col = col + 1;

        }

    }else if (mode == 1){
        //no space
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //ID already exists
        //O(1) average run time
        if(find(ID) == 1){
            cout << "failure" << endl;
            return;
        }//primary hash
        int idx = prim_hash(ID);
        //walk along linked list and insert sorted
        Node* curr = table[idx].getHead();
        while (curr != nullptr){
            //found ID, failure
            if(curr->getid() == ID){
                cout << "failure" << endl;
                return;
            }
            //current node ID larger, insert infront
            if(curr->getid()>ID){
                Node* prev = curr->getprev();
                Node* next = curr->getnext();

                //initialize new node
                Node* new_node = new Node();
                new_node->setid(ID);
                new_node->setpayload(charstring);
                unsigned int checksum = new_node->compute_checksum();
                new_node->setchecksum(checksum);

                //set new links if possible
                if(prev != nullptr){
                    prev->setnext(new_node);
                }
                
                new_node->setprev(prev);
            
                new_node->setnext(curr);
                curr->setprev(new_node);
                //increment num_stored
                cout << "success" << endl;
                num_stored = num_stored + 1;
                //set new head if inserted infront of original head
                if(curr == table[idx].getHead()){
                    table[idx].setHead(new_node);
                }
                return;
            }
            //need to insert after last node
            if(curr->getnext() == nullptr){

                Node* new_node = new Node();
                new_node->setid(ID);
                new_node->setpayload(charstring);
                unsigned int checksum = new_node->compute_checksum();
                new_node->setchecksum(checksum);

                curr->setnext(new_node);
                new_node->setprev(curr);
                cout << "success" << endl;
                num_stored = num_stored + 1;    
                return;
                    
            }
            curr = curr->getnext();
        }
        //if no chain exists yet
        Node* new_node = new Node();
        new_node->setid(ID);
        new_node->setpayload(charstring);
        unsigned int checksum = new_node->compute_checksum();
        new_node->setchecksum(checksum);
        table[idx].setHead(new_node);
        cout << "success" << endl;
        num_stored = num_stored + 1;    
        return;
    } 
}
//delete id from hashtable
//open address worst case runtime: O(size of hash table),
//average runtime: O(average collisions)
//chaining worst case: O(1) + O(IDs)
//average case: O(1) + O(load factor)
//where load factor is number of IDs/size , if number of IDs = O(size), then O(load factor) = O(1)
// average is O(1), when number of items is linearly proportional to size of hash table.
void HashTable::DELETE(unsigned int ID){
    if(mode == 0){
        //open addressing delete
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //compute double hash until exhausted
        int col = 0;
        while(col<size){
            int idx = double_hash(ID, col);
            //empty slot on collision path while id not found
            if(table[idx].getState() == -1){
                break;
            }//deleted
            if(table[idx].getState() == 1){
                col = col + 1;
                continue;
            }
            //id found
            if (table[idx].getID() == ID){
                //set 0
                table[idx].setID(0);
                // set state as deleted
                table[idx].setState(1);
                //decrease num stored
                num_stored = num_stored - 1;
                cout << "success" << endl;
                return;
            }
           col = col + 1;
        }
        //id not found
        cout << "failure" << endl;
        return;

    }else if(mode == 1){
        //chaining
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //primary hash
        int idx = prim_hash(ID);
        //walk along node
        Node* curr = table[idx].getHead();
        while(curr != nullptr){
            //chain is sorted therefore will not find node
            if(curr->getid() > ID){
                break;
            }
            //found node
            if(curr->getid() == ID){
                Node* prev = curr->getprev();
                Node* next = curr->getnext();
                //set new links of possible
                if (prev != nullptr){
                    prev->setnext(next);
                }
                if (next != nullptr){
                    next->setprev(prev);
                }
                //if node to be deleted is the current head
                if(curr == table[idx].getHead()){
                    table[idx].setHead(next);
                }

                curr->setid(0);
                //delete node
                delete curr;
                curr = nullptr;
                //decrement
                num_stored = num_stored - 1;

                cout << "success" << endl;
                return;


            }
            curr = curr->getnext();
        }
        cout << "failure" << endl;
        return;

    }
}

//corrupt a payload
//Open addressing, worst case runtime: O(size of hashtable)
//average run time: O(1) (from find()) + O(average number of collisions)
//chaining worst case runtime: O(hash) + O(number of IDs) = O(1) + O(IDs)
//average runtime: O(1) (from find()) + O(load factor) 
//where load factor is number of IDs/size , if number of IDs = O(size), then O(load factor) = O(1)
// average is O(1), when number of items is linearly proportional to size of hash table.
void HashTable::CORRUPT(unsigned int ID, const string& charstring){
    if (mode == 0){
        //open addressing corrupt
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //ID doesnt exist
        if(find(ID) == 0){
            cout << "failure" << endl;
            return;
        }
        int col = 0;
        //hash until ID found
        while (col < size){
            int idx = double_hash(ID, col);
            //empty slot on collision path while id not found
            if(table[idx].getState() == -1){
                break;
            }//deleted
            if(table[idx].getState() == 1){
                col = col + 1;
                continue;
            }
            if(table[idx].getID() == ID){
                table[idx].setPayload(charstring);
                cout << "success" << endl;
                return;
            }
            col = col + 1;
        }

    }else if (mode == 1){
        //chaining corrupt
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //ID doesnt exist
        if(find(ID) == 0){
            cout << "failure" << endl;
            return;
        }
        //primary hash
        int idx = prim_hash(ID);
        //walk along node until ID found
        Node* curr = table[idx].getHead();
        while(curr != nullptr){
            if(curr->getid() == ID){
                curr->setpayload(charstring);
                cout << "success" << endl;
                return;
            }
            curr = curr->getnext();
        }
    }

}

void HashTable::VALIDATE(unsigned int ID){
    if (mode == 0){
        //open addressing
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //ID doesnt exist
        if(find(ID) == 0){
            cout << "failure" << endl;
            return;
        }
        int col = 0;
        //hash till found
        while(col < size){
            int idx = double_hash(ID, col);
            //empty slot on collision path while id not found
            if(table[idx].getState() == -1){
                break;
            }//deleted
            if(table[idx].getState() == 1){
                col = col + 1;
                continue;
            }
            if(table[idx].getID() == ID){
                //compare sums
                if(table[idx].getChecksum() == table[idx].compute_checksum()){
                    cout << "valid" << endl;
                    return;
                } else {
                    cout << "invalid" << endl;
                    return;
                }
            }
            col = col + 1;
        }

    }else if (mode == 1){
        //chaining
        if(size == 0){
            cout << "failure" << endl;
            return;
        }
        //ID doesnt exist
        if(find(ID) == 0){
            cout << "failure" << endl;
            return;
        }
        int idx = prim_hash(ID);
        //walk along linked list until found
        Node* curr = table[idx].getHead();
        while(curr != nullptr){
            if(curr->getid() == ID){
                //compare sums
                if(curr->compute_checksum() == curr->getchecksum()){
                    cout << "valid" << endl;
                    return;
                } else {
                    cout << "invalid" << endl;
                    return;
                }
            }
            curr = curr->getnext();
        }
    } 
}

void HashTable::PRINT(int i){
    if(mode == 0){
        return;
    }
    if(size == 0){
        cout << "chain is empty" << endl;
        return;
    }
    if(size  <= i || i < 0){
        cout << "chain is empty" << endl;
        return;
    }
    if(table[i].getHead() == nullptr){
        cout << "chain is empty" << endl;
        return;
    }
    Node* curr = table[i].getHead();
    while(curr != nullptr){
        cout << curr->getid() << " " ;
        if(curr->getnext() == nullptr){
            cout << endl;
        }
        curr = curr->getnext();
    }
}

void HashTable::EXIT(){
    
}