#ifndef NLAMONTA_P0_H
#define NLAMONTA_P0_H

class map {
    private:

//         Members:
//  *   - int N, M: grid height (rows) and width (cols).
//  *   - double K: strength parameter (>0)
//  *   - double** mapx, mapy: N×M, stores potentials.
//  *   - int** goal, obst: N×M indicates where obstacle and goals are in the grid.
        int M = 0;
        int N = 0;
        double K = 1.0;

        double** mapx = nullptr;
        double** mapy = nullptr;
        int** goal = nullptr;
        int** obst = nullptr;



    public:
        //constructor & destructor
        map();          
        ~map();

        //create map of size NxM initialized to zero
        void CREATE(int new_N, int new_M);

        
        //resets potentials in grid to zero
        void CLEAR();
        //place obstacles and goals in the grid
        void POINT(char T, int x, int y);
        //access potential vector at any point on grid
        void MOVE(int x, int y);
        //change k value
        void UPDATE(double k_new);
        //exit/close the program
        void EXIT();
        

};

#endif