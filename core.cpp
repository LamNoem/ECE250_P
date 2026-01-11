#include <iostream>

#include <cmath>
using namespace std;

//circular deque 
class Deque {
private:
    int* data_{};
    int cap_{4};       // min capacity = 2
    int front_{0};     // logical front index
    int size_{0};

    

public:
    Deque();
    ~Deque();

    void reallocate(int new_cap);

    int size() const;
    int capacity() const;
    bool empty() const;

    int front() const ;
    int back()  const;

    int get_at_index(int i) const;

    void push_back(int task);

    int pop_front();

    int pop_back();
   

    void clear_deque();

    bool full();
};

class CPU {
    private:


        int core_num_{0};
        Deque* cores_{nullptr}; 


        int min_core_{-1};
        int max_core_{-1};  
        



    public:
        //constructor & destructor
        CPU();          
        ~CPU();

        void compute_min_max();
        void compute_min_max_excluding(int C_ID);
        //create map of size NxM initialized to zero
        void ON(int N);

        
        //resets potentials in grid to zero
        void SPAWN(int P_ID);
        //place obstacles and goals in the grid
        void RUN(int C_ID);
        //access potential vector at any point on grid
        void SLEEP(int C_ID);
        //change k value
        void SHUTDOWN();

        void CAPACITY(int C_ID);

        void SIZE(int C_ID);
        //exit/close the program
        void EXIT();
        

};


//circular deque
//individual deque class, while CPU class manages multiple deques (cores)

//constructor
Deque::Deque() { 
    data_ = new int[cap_]{}; 
}
//destructor
Deque::~Deque(){ 
    delete[] data_; 
    data_ = nullptr;
}

//number of tasks
int Deque::size() const { 
    return size_; 
}

//amount of memory allocated
int Deque::capacity() const { 
    return cap_; 
}

//check if empty
bool Deque::empty() const { 
    return size_ == 0; 
}

//returns front of deque
int Deque::front() const {
    return data_[front_];
}

//returns back of deque
int Deque::back()  const { 
    return data_[(front_ + size_ - 1) % cap_]; 
}

// returns the ith task in the deck
int Deque::get_at_index(int i) const { 
    return data_[(front_ + i) % cap_]; 
}

//add task to back of deque
void Deque::push_back(int task) {
    if (size_ == cap_) {
        reallocate(cap_ * 2);
    }
        
    data_[(front_ + size_) % cap_] = task;
    size_ = size_ + 1;
}

//remove task from front of deque
int Deque::pop_front() {
    if (size_ == 0) {
        return 0;
    }
    int task = data_[front_];
    data_[front_] = 0;
    //% gives us the remainder if we go over the capacity, so we loop back to the beginning
    front_ = (front_ + 1) % cap_;
    size_ = size_ -1;
    if ((cap_ > 2)&& (4 * size_ == cap_)) {
        reallocate(cap_ / 2);
    }
    return task;
}

//remove task from back of deque
int Deque::pop_back() {
    if (size_ == 0){
        return 0;
    }
    int task = data_[(front_ + size_ - 1) % cap_];
    data_[(front_ + size_ - 1) % cap_] = 0;
    size_= size_ - 1;
    if ((cap_ > 2) && (4 * size_ == cap_)){
        reallocate(cap_ / 2);
    } 
    return task;
}
   
//clear all tasks from deque
void Deque::clear_deque() {
    for (int i = 0; i < size_; ++i) {
        data_[(front_ + i) % cap_] = 0;
    }

    size_ = 0; 
    front_ = 0;
}

//check if full
bool Deque::full() {
    return (size_ == cap_);
}

//resize the deque
void Deque::reallocate(int new_cap){
    int* temp = new int[new_cap]{};         
    for (int i = 0; i < size_; ++i) {
        temp[i] = data_[(front_ + i) % cap_];
    }
    delete[] data_;
    data_ = temp;
    cap_ = new_cap;
    front_ = 0;
}
   

//constructor
CPU::CPU() : core_num_(0), cores_(nullptr), min_core_(-1), max_core_(-1){}

//compute min and max core indices
void CPU::compute_min_max(){
    //default values
    if (cores_ == nullptr){
        min_core_ = -1;
        max_core_ = -1;
        return;
    }
    //lone core conditoin
    if(core_num_ == 1){
        min_core_ = 0;
        max_core_ = 0;
        return;
    }
    //iterate through cores
    for (int core = 0; core < core_num_; core++){
        //avoid segmentation fault
        if (min_core_ == -1){
                min_core_ = core;
        }
        if(max_core_ == -1){
            max_core_ = core;
        }
        
        //tie breaker with lowest index
        if (cores_[core].size() == cores_[min_core_].size()){
            if (core < min_core_){
                min_core_ = core;
            }
        }
        // if smaller size, choose that core
        if (cores_[core].size() < cores_[min_core_].size()){
            min_core_ = core;
        }
        //tie breaker with lowest index
        if (cores_[core].size() == cores_[max_core_].size()){
            if (core < max_core_){
                max_core_ = core;
            }
        }
        // if larger size, choose that core
        if (cores_[core].size() > cores_[max_core_].size()){
            max_core_ = core;
        }
    }
    
}

//compute min and max core indices excluding a specific core
void CPU::compute_min_max_excluding(int C_ID){
    if (cores_ == nullptr){
        min_core_ = -1;
        max_core_ = -1;
        
    }

    if(core_num_ == 1){
        min_core_ = 0;
        max_core_ = 0;
        return;
    }

    for (int core = 0; core < core_num_; core++){
        //avoiding segmentation fault
        if((core != C_ID)&&(max_core_ == -1)){
            max_core_ = core;
        }
         if((core != C_ID)&&(min_core_ == -1)){
            min_core_ = core;
        }
        //exclude C_ID core
        if (core == C_ID){
            continue;
        }

        //tie breaker with lowest index
        if (cores_[core].size() == cores_[min_core_].size()){
            if (core < min_core_){
                min_core_ = core;
            }
        }
        // if smaller size, choose that core
        if (cores_[core].size() < cores_[min_core_].size()){
            min_core_ = core;
        }
        //tie breaker with lowest index
        if (cores_[core].size() == cores_[max_core_].size()){
            if (core < max_core_){
                max_core_ = core;
            }
        }
        // if larger size, choose that core
        if (cores_[core].size() > cores_[max_core_].size()){
            max_core_ = core;
        }
    }
    
}

void CPU::ON(int N) {
    //check if cpu instance exists already
    if (cores_ != nullptr){
        cout << "failure" << endl;
      
    }else{
        core_num_ = N;
        cores_ = new Deque[N];
        //compute_min_max();
        cout << "success" << endl;

    }
    
  
}

//destructor
CPU::~CPU(){
    // Free dynamically allocated memory
    if (cores_ != nullptr){
        delete[] cores_; 
        cores_ = nullptr;
    }
}

void CPU::SPAWN(int P_ID){
    
    //failure if p_id non_positive
    if ((P_ID <= 0)|| (cores_ == nullptr)){
        cout << "failure" << endl;
    }else{
        //avoid segmentation fault
        compute_min_max();
        //check not full, resize if needed
        if(cores_[min_core_].full()){
            cores_[min_core_].reallocate(cores_[min_core_].capacity()*2);
        }
        //assign to minimum core
        cores_[min_core_].push_back(P_ID);

        //check if wasted capacity, resize if needed
        if(4*cores_[min_core_].size()==cores_[min_core_].capacity()){
            if(cores_[min_core_].capacity()>2){
            cores_[min_core_].reallocate(cores_[min_core_].capacity()/2);
            }
        }
        cout << "core " << min_core_ << " assigned task " << P_ID << endl;
        
    }
    
}


void CPU::RUN(int C_ID){
    
    //check for failure
    if((C_ID>=core_num_)||(C_ID < 0)||(cores_ == nullptr)){
        cout << "failure" << endl;
    // if size is zero, steal from busiest core
    }else if (cores_[C_ID].size() == 0){
        //avoid segmentation fault
        compute_min_max_excluding(C_ID);
        cout << "core " << C_ID << " has no tasks to run" << endl;
        //lone core check
        if(core_num_ == 1){
            return;
        }

        //check if full
        if(cores_[C_ID].size() == cores_[C_ID].capacity() ){
            cores_[C_ID].reallocate(cores_[C_ID].capacity()*2);
        }

        //steal task from busy core
        if(!cores_[max_core_].empty()){
            //int busy_core_task = cores_[max_core_].back();
            //cores_[max_core_].pop_back();
            int busy_core_task = cores_[max_core_].pop_back();
            cores_[C_ID].push_back(busy_core_task);
            
        }
    
    // if size not zero, run next task in queue
    }else{
        
        
        
        cout << "core " << C_ID << " is running task " << cores_[C_ID].front()<< endl;
        // "remove" task from queue 
        cores_[C_ID].pop_front();

        //check if queue now empty, steal if so
        if (cores_[C_ID].empty()){
            //lone core check

            if(core_num_ == 1){
                return;
            }

            //check if full, perhaps unnecessary, but for safety
            if (cores_[C_ID].full()){
                cores_[C_ID].reallocate(cores_[C_ID].capacity()*2);
            }
            
            // assign task from busiest core to current 
            compute_min_max_excluding(C_ID);
            if(!cores_[max_core_].empty()){

                //int busy_core_task = cores_[max_core_].back();
                //cores_[max_core_].pop_back();
                int busy_core_task = cores_[max_core_].pop_back();
                cores_[C_ID].push_back(busy_core_task);
            }
            


        }
       
    }

}


void CPU::SLEEP(int C_ID){
    //check failure
    if((C_ID>=core_num_)||(C_ID < 0)||(cores_ == nullptr)){
        cout << "failure" << endl;
        return;
    //no tasks
    }else if(cores_[C_ID].size() == 0){
        cout << "core " << C_ID << " has no tasks to assign" << endl;
    }else if(core_num_ == 1){
        //only one core, cannot assign tasks anywhere else
        
        return;
    //normal operation 
    }else{
        //avoid segmentation fault
        compute_min_max_excluding(C_ID);
        //store original size
        int track_size = cores_[C_ID].size();
        // for each task in the core, find least busy core and assign to it
        for (int task = cores_[C_ID].size()-1; task >= 0; task --){
            if(task <0){
                break;
            }
            if(task == 0){
                cout << "task " << cores_[C_ID].back() << " assigned to core " << min_core_ << endl;
            }else{
                cout << "task " << cores_[C_ID].back() << " assigned to core " << min_core_ << " ";
            }
            //assign to least busy core
            //cores_[min_core_].push_back(cores_[C_ID].back());
            //cores_[C_ID].pop_back();
            cores_[min_core_].push_back(cores_[C_ID].pop_back());
            //recompute least busy core
            compute_min_max_excluding(C_ID);
            
        }
         
    }
    
}

void CPU::SHUTDOWN(){
    //check for failure
    if(cores_ == nullptr){
        cout << "no tasks to remove" << endl;
    //check empty
    }else{
        int sum = 0;
        for(int core = 0; core < core_num_; core++){
            sum = cores_[core].size() + sum;
        }
        if (sum == 0){
            cout << "no tasks to remove" << endl;
            return;
        }
    }
    // for each core, for each task in that core, "remove" 
    for(int core = 0; core < core_num_; core++){
        int track_size = cores_[core].size();
        for(int task = 0; task < track_size; task++){
            cout << "deleting task " << cores_[core].pop_front() << " from core " << core << " ";
            //cores_[core].pop_front();
        }
    }

    cout << endl;

}

void CPU::SIZE(int C_ID){
    if((C_ID>=core_num_)||(C_ID < 0)||(cores_ == nullptr)){
        cout << "failure" << endl;
        return;
    }else{
        cout << "size is " << cores_[C_ID].size() << endl;
    }
}

void CPU::CAPACITY(int C_ID){
    if((C_ID>=core_num_)||(C_ID < 0)||(cores_ == nullptr)){
        cout << "failure" << endl;
        return;
    }else{
        cout << "capacity is " << cores_[C_ID].capacity() << endl;
    }
} 

void CPU::EXIT(){
    
    // Free goal grid if allocated.
    if (cores_ != nullptr){
        
        delete[] cores_; // Deallocate each row
        cores_ = nullptr;
     
    }


}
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