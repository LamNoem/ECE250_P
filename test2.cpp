#include <iostream>
#include <cmath>
#include <vector>
#include <string>

//fixes:
// add ; to end of each class
//flip public, private
//in stack constructor, erase useless stuff
//missing return statements, and check wrong size in push_front and push_fron temp
//pop_front_temp no size check
//pop_fron size check and modulo
//remove changed completely

using namespace std;

//stack where you can remove a specific plate
class Stack{

    private:

        int parked[5]{0};
        int temp[5]{0};
        int cap{0};
        int size{0};
        int size_temp{0};


    public:

        Stack(int K = 5);
        ~Stack();

        void push_front(int plate);
        void push_front_temp(int plate);
        void remove(int plate);
        int pop_front_temp();
        int pop_front(){
            if(size == 0){
                cout << "failure" << endl;
                return -1;
            }
            //front to access
            int front = (cap)-(size);
            int val = parked[front];
            parked[front] = 0;
            size = size -1;
            return val;
        }

};

Stack::Stack(int K){
    if(K > 5){
        cap = 5;
    }
    cap = K;
    //changed
}

Stack::~Stack(){
    
}

void Stack::push_front(int plate){
    //changed
    if(size == cap){
        cout << "failure" << endl;
        return;
    }

    parked[(cap)-(size+1)] = plate;

    cout << "Parked: " << plate << endl;

    size = size + 1;
}
void Stack::push_front_temp(int plate){
    //changed
    if(size_temp == cap){
        cout << "failure" << endl;
        return;
    }

    

    temp[(cap)-(size_temp+1)] = plate;

    size_temp = size_temp + 1;
}

int Stack::pop_front_temp(){
    //changed
    if (size_temp == 0){
        cout << "failure" << endl;
        return -1;
    }
    int front = (cap)-(size_temp);
    int plate = temp[front];
    temp[front] = 0;

    size_temp = size_temp -1;


    return plate;


}

//completely changed
void Stack::remove(int plate) {
    if (size == 0) {
        cout << "failure" << endl;
        return;
    }

    bool found = false;

    // Move cars from main stack to temp until find 'plate'
    //front is at parked[cap - size]
    while (size > 0) {
        int idx = cap - size;   
        int curr = parked[idx];
        parked[idx] = 0;
        size--;

        if (curr == plate) {
            found = true;          // removed the target
            break;
        } else if (curr != 0) {
            // only real cars, not zeros, go to temp
            push_front_temp(curr);
        }
    }

    if (!found) {
        cout << "failure" << endl;
    }

    // Move cars back from temp to main stack
    while (size_temp > 0) {
        int p = pop_front_temp();
        if (p != -1) {
            push_front(p);
        }
    }
}

class Queue{
    private:
        int waiting[5]{0};
        
        int cap{0};
        int size{0};
        //change here
        int front{0};
    

    public:
        Queue(int K);
        ~Queue();
        int pop_front();
        void  push_back(int plate);



};

Queue::Queue(int K){
    cap = K;
    size = 0;
    front = 0;
    
    //int waiting[K]{0};
    
}
Queue::~Queue(){

}


int Queue::pop_front(){
    //changed
    if (size == 0){
        cout << "failure" << endl;
        return -1;
    }

    //int front = ((cap)-(size))%cap;
    
    int plate = waiting[front];

    waiting[front] = 0;

    size = size-1;
    //changed
    front = (front + 1)%cap;

    return plate;
}

void Queue::push_back(int plate){
    if(size == cap){
        //changed
        cout << "failure" << endl;
        return;
    }

    cout << "success" << endl;

    //int back =( (((cap)-(size))%cap) + (size -1 ))% cap
    int back = (front + size )%cap;

    waiting[back] = plate;
    size = size + 1;

}




int main(){
    int val1;
    cin >> val1;
    Stack pstack = Stack(val1);
    Queue WQ = Queue(val1);


    
    int val2;

    

    string cmd;
    
    
    

    while(cin >> cmd){
        
        if(cmd == "ARRIVE"){
            cin >> val1 ;
            WQ.push_back(val1);
            //cout << "success" << endl;
        }
        else if(cmd == "PARK"){
            //cin >> val1;
            int p = WQ.pop_front();
            //changed
            if (p==-1){
                continue;
            }
            pstack.push_front(p);
        }else if(cmd == "exit"){
            cin >> val1;
            pstack.remove(val1);
        
        }else{

            
            break;
        }
        
    }

    // delete cpu;
    // cpu = nullptr;
    return 0;

}