#ifndef NLAMONTA_P2_H
#define NLAMONTA_P2_H


#include <iostream>
#include <vector>

#include <cmath>
#include <string>
using namespace std;


//Node class for chaining
class Node {
    private:

        //id within each node 
        unsigned int id{0};
        //payload array
        char payload[500]; //max 500 chars
        // chech sum variable
        unsigned int checksum{0};
        //doubly linked list
        Node* next{nullptr};

        Node* prev{nullptr};

    public:
        //constructor & destructor
        Node();          
        ~Node();
        //link getters
        Node* getnext();
        Node* getprev();
        //link setters
        void setnext(Node* new_next);
        void setprev(Node* new_prev);
        
        //for chaining
        void setid(unsigned int new_id);
        void setpayload(const std::string& charstring);
        unsigned int compute_checksum();
        void setchecksum(int new_checksum);       
        int getchecksum();

        unsigned int getid();

        const char* getPayload() const;
        


};

//compatible with open addressing and chaining
class Slot {
private:

    //for open addressing
    unsigned int id{0};
    char payload[500]; //max 500 chars
    unsigned int checksum{0};
    int state{-1}; //-1: empty, 0: occupied, 1: deleted

    // for chaining

    Node* head{nullptr};
    

public:

    //constructor & destructor
    Slot();          
    ~Slot();

    //for open addressing

    void setPayload(const std::string& charstring);

    void setChecksum(int new_checksum);

    unsigned int compute_checksum();

    void setID(unsigned int new_id);

    void setState(int new_state);

    unsigned int getID();

    int getState();

    int getChecksum();

    const char* getPayload() const;

    //for chaining

    Node* getHead();
    //Node* getTail();
    void setHead(Node* new_head);
    //void setTail(Node* new_tail);

    

    
};


//highest level class, manages the slots and the modes
class HashTable{

    private:
        //number of slots
        int size{0};
        //amount of keys stored
        int num_stored{0};
        //current mode
        int mode{-1}; //open addressing (0) or chaining (1)

        //a vector of Slot data structures. A slot can handle both open addressing and chaining
        vector<Slot> table;

    public:
        HashTable();
        ~HashTable();
        //hash functions
        int prim_hash(unsigned int id);
        int sec_hash(unsigned int id);
        int double_hash(unsigned int id, int col);

        void NEW( int N, int T);

        void SEARCH(unsigned int ID);
        
        //does key exist
        int find(unsigned int ID);

        void STORE(unsigned int ID, const string& charstring);

        void DELETE(unsigned int ID);

        void CORRUPT(unsigned int ID, const string& charstring);

        void VALIDATE(unsigned int ID);

        void PRINT(int i);

        void EXIT();

};



#endif
