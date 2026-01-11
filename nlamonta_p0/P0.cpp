#include "nlamonta_p0.h"
#include <iostream>
using namespace std;
#include <cmath>

//Potential-field grid implementation with dynamic allocation.
//Coordinate convention:
// - Grid has N rows (y dimension) and M columns (x dimension).

// Default construct
// Initializes dimensions to 0, K to 1.0, and all pointers to nullptr.
//  * No memory is allocated here.
map::map() : M(0), N(0), K(1.0), mapx(nullptr), mapy(nullptr), goal(nullptr), obst(nullptr) {}

void map::CREATE(int new_N, int new_M) {
    //free goal grid
    if (goal != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] goal[i]; // Deallocate each row
            goal[i] = nullptr;
        }
        delete[] goal; // Deallocate array of row pointers
        goal = nullptr;
    }
    //free obstacle grid
    if (obst != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] obst[i]; // Deallocate each row
            obst[i] = nullptr;
        }
        delete[] obst; // Deallocate array of row pointers
        obst = nullptr;
    }
            
    //free x_potential grid    
    if (mapx != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] mapx[i]; // Deallocate each row
            mapx[i] = nullptr;
        }
        delete[] mapx; // Deallocate array of row pointers
        mapx = nullptr;
    }
    //free y_potential grid
    if (mapy != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] mapy[i]; // Deallocate each row
            mapy[i] = nullptr;
        }
        delete[] mapy; // Deallocate array of row pointers
        mapy = nullptr;
    }
    //grid dimensions         
    N = new_N;
    M = new_M;

    // N is y/rows; M is x/cols.

    // Allocate new grids (row-pointer arrays).
    //allocate space for the number of rows
    //creates a pointer that can store N pointers, since mapx is a double pointer (a pointer to pointers)
    mapx = new double*[N];
    mapy = new double*[N];
    goal = new int*[N];
    obst = new int*[N];

    //allocate space for columns
    for (int i = 0; i < N; ++i) {
        mapx[i] = new double[M];
        mapy[i] = new double[M];
        goal[i] = new int[M];
        obst[i] = new int[M];
    }
    //initialize values to zero
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < M; ++c) {
            mapx[r][c] = 0.0;
            mapy[r][c] = 0.0;
            goal[r][c] = 0;
            obst[r][c] = 0;
        }
    }

    cout << "success" << endl;
}

//destructor
map::~map(){
    // Free goal grid if allocated.
    if (goal != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] goal[i]; // Deallocate each row
            goal[i] = nullptr;
        }
        delete[] goal; // Deallocate array of row pointers
        goal = nullptr;
    }
    // Free obstacle grid if allocated
    if (obst != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] obst[i]; // Deallocate each row
            obst[i] = nullptr;
        }
        delete[] obst; // Deallocate array of row pointers
        obst = nullptr;
    }
            
    // Free mapx  if allocated.
    if (mapx != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] mapx[i]; // Deallocate each row
            mapx[i] = nullptr;
        }
        delete[] mapx; // Deallocate array of row pointers
        mapx = nullptr;
    }
    // Free mapy if allocated.
    if (mapy != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] mapy[i]; // Deallocate each row
            mapy[i] = nullptr;
        }
        delete[] mapy; // Deallocate array of row pointers
        mapy = nullptr;
    }

}

void map::CLEAR(){
    //if map exists, set values to zero.
    if ((mapx != nullptr) && (mapy != nullptr)){
        for (int row=0; row<N; row++){
            for (int col = 0; col <M; col++){
                mapx[row][col] = 0;
                mapy[row][col] = 0;
            }
        }
    }else{
        cout << "failure" << endl;
        return;
    }

    if ((obst != nullptr) && (goal != nullptr)){
        for (int row=0; row<N; row++){
            for (int col = 0; col <M; col++){
                obst[row][col] = 0;
                goal[row][col] = 0;
            }
        }
    }

    cout << "success" << endl;
    
}


void map::POINT(char T, int x, int y){
    // if i overwrite a previous goal or obstacle if have to recompute all the goals and obstacles at each point
    //could make more efficient by making a test case  for when overwriting happens or not

    //verify correct dimensions
    if ((y>= N) || (y < 0)){
        cout << "failure" << std::endl;
        
    }else if ((x>= M )||( x < 0)){
        cout << "failure" << std::endl;
    //verify map exists
    } else if ((mapx == nullptr) || (mapy == nullptr) || (obst == nullptr) || (goal == nullptr)){

        cout << "failure" << endl;
    //set goal or obstacle
    }else{
        //overwrite any existing goals or obstacles
        
        if (T == 'G'){
            
            obst[y][x] = 0;
            goal[y][x] = 1;
        }
        if (T == 'O'){
            
            goal[y][x] = 0;
            obst[y][x] = 1;
        }
        //clear to recompute (needed if a goal or obstacle was overwritten)
        if ((mapx != nullptr) && (mapy != nullptr)){
            for (int row=0; row<N; row++){
                for (int col = 0; col <M; col++){
                    mapx[row][col] = 0;
                    mapy[row][col] = 0;
                }
            }
        }
        
        //two for loops iterate through to find obstacles and goals
        for (int g_row=0; g_row<N; g_row++){
            for (int g_col = 0; g_col <M; g_col++){
                
                if((goal[g_row][g_col] == 1) || (obst[g_row][g_col] == 1)){
                    

                    //if goal or obstacle found, iterate through grid to calculate the resulting potentials (from that goal or obstacle)
                    for (int row=0; row<N; row++){

                        for (int col=0; col<M; col++){
                            //calculate distance of current grid square from the obstacle or goal being considered
                            float dist = sqrt((col - g_col)*(col-g_col) + (row - g_row)*(row-g_row));
                            
                            //minus potential if a goal is being considered
                            if((goal[g_row][g_col] == 1)){
                                //if current coordinate and goal are at the same position, the potential is zero
                                if(dist == 0){
                                    mapx[row][col] += 0;
                                    mapy[row][col] += 0;
                                }else{
                                    
                                    mapx[row][col] += -K/dist;
                                    mapy[row][col] += -K/dist;
                                }
                            
                            }
                            //add potential if a obstacle is being considered
                            if((obst[g_row][g_col] == 1)){
                                //if current coordinate and obstacle are at the same position, the potential is zero
                                if(dist == 0){
                                    mapx[row][col] += 0;
                                    mapy[row][col] += 0;
                                }else{
                                    
                                    mapx[row][col] += K/dist;
                                    mapy[row][col] += K/dist;
                                }
                            }
                        }

                    }


                }
            
            }
        }

        cout << "success" << endl;
    }



}

//destructor
void map::MOVE(int x, int y){
    //check the coordinates are within bounds
    if ((y>= N) || (y < 0)){
        cout << "failure" << std::endl;
        
    }else if ((x>= M )|| (x < 0)){
        cout << "failure" << std::endl;
    //check that map exists
    } else if ((mapx == nullptr) || (mapy == nullptr)){

        cout << "failure" << endl;
        
    }else{
        //output potentials
        cout << mapx[y][x] <<" " << mapy[y][x] << endl;
        
    }

    
}

void map::UPDATE(double k_new){

    
    //check for valid k value
    if(k_new <= 0.0){
        cout << "failure" << endl;
    //check that map exists
    } else if ((mapx == nullptr) || (mapy == nullptr) || (k_new <= 0.0) || (obst == nullptr) || (goal == nullptr)){

        cout << "failure" << endl;

    }else{
        //reset to zero to update potentials
        if ((mapx != nullptr) && (mapy != nullptr)){
            for (int row=0; row<N; row++){
                for (int col = 0; col <M; col++){
                    mapx[row][col] = 0;
                    mapy[row][col] = 0;
                }
            }
        }
        //change k value
        K = k_new;
        //two for loops iterate through to find obstacles and goals
        for (int g_row=0; g_row<N; g_row++){
            for (int g_col = 0; g_col <M; g_col++){
                if((goal[g_row][g_col] == 1) || (obst[g_row][g_col] == 1)){
                //if goal or obstacle found, iterate through grid to calculate the resulting potentials (from that goal or obstacle)
                    for (int row=0; row<N; row++){

                        for (int col=0; col<M; col++){
                            //calculate distance of current grid square from the obstacle or goal being considered
                            float dist = sqrt((col - g_col)*(col-g_col) + (row - g_row)*(row-g_row));
                            //minus potential if a goal is being considered
                            if((goal[g_row][g_col] == 1)){
                                //if current coordinate and goal are at the same position, the potential is zero
                                if(dist == 0){
                                    mapx[row][col] += 0;
                                    mapy[row][col] += 0;
                                }else{
                                    mapx[row][col] += -K/dist;
                                    mapy[row][col] += -K/dist;
                                }
                            
                            }
                            //add potential if a obstacle is being considered
                            if((obst[g_row][g_col] == 1)){
                                if(dist == 0){
                                    //if current coordinate and obstacle are at the same position, the potential is zero
                                    mapx[row][col] += 0;
                                    mapy[row][col] += 0;
                                }else{
                                    mapx[row][col] += K/dist;
                                    mapy[row][col] += K/dist;
                                }
                            }
                        }

                    }


                }
            
            }
        }

        cout << "success" << endl;

    }
    

    

}

void map::EXIT(){
    
    //free all dynamically allocated memory before exit
    if (goal != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] goal[i]; // Deallocate each row
            goal[i] = nullptr;
        }
        delete[] goal; // Deallocate array of row pointers
        goal = nullptr;
    }

    if (obst != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] obst[i]; // Deallocate each row
            obst[i] = nullptr;
        }
        delete[] obst; // Deallocate array of row pointers
        obst = nullptr;
    }
            
            
    if (mapx != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] mapx[i]; // Deallocate each row
            mapx[i] = nullptr;
        }
        delete[] mapx; // Deallocate array of row pointers
        mapx = nullptr;
    }

    if (mapy != nullptr){
        for (int i = 0; i < N; ++i) {
            delete[] mapy[i]; // Deallocate each row
            mapy[i] = nullptr;
        }
        delete[] mapy; // Deallocate array of row pointers
        mapy = nullptr;
    }

    
    


}