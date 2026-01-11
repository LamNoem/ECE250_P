#ifndef NLAMONTA_P1_H
#define NLAMONTA_P1_H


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



#endif
