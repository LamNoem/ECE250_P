//screenshot1
#include <iostream>
#include<vector>
#include<cmath>
#include<functional>
#include <tuple>
using namespace std;

vector<double> gauss_seidel(vector<vector<double>>& A, vector<double>& b, double tol = 0.01, int max_iters=100){
    bool true_a = true;
    bool true_b = true;
    bool true_c = true;
    double sum = 0.0;
    //check shape

    size_t n=A.size();
    if(n==0||A[0].size()!=n||b.size()!=n){
        throw invalid_argument("A must be square and match b");
    }

    //pivot if necessary (it is necessary otherwise doesn't converge)

    for(size_t k = 0; k< n; k++){
        size_t p = k;
        for(size_t i = k+1; i<n; i++){
            if(fabs(A[i][k])>fabs(A[p][k])){
                p = i;
            }
            
        }
        if(p!=k){ 
                // vector<double> temp = A[p];
                // A[p] = A[k];
                // A[k] = temp;
                

                swap(A[p],A[k]);
                
                swap(b[p],b[k]);
        }
    }

    //gauss seidel formula
    vector<double> x(n,0.0), xprev(n);
    for(int it=0; it<max_iters;it++){
        xprev = x;
        for (size_t i = 0; i< n; i++){
            double aii = A[i][i];
            if(fabs(aii)<1e-15){
                throw runtime_error("Zero diagonal pivot");
            }
            double s = 0.0;
            //computations possible with more recent terms
            for(size_t j = 0; j< i; j++){
                s+=A[i][j]*x[j];
            }
            //computations with previous terms
            for(size_t j = i+1; j< n; j++){
                s+=A[i][j]*xprev[j];
            }
            //update
            x[i] = (b[i] - s)/aii;

        }
        
        //compute the maximum relative approxmate error
        
        double rel_approx_err = 0;
        for(size_t i = 0; i< n; i++){

            rel_approx_err = max(rel_approx_err, fabs(((x[i]-xprev[i])/x[i])*100));
        }
        //cout << rel_approx_err << " error" << endl;
        if ((rel_approx_err < 0.01) && true_a) {
            true_a = false;
            cout << "For Absolute Relative Approximate Error <0.01%, the number of iterations is: " << it << endl;
            cout << "The Solution for your system of equations is: " << endl;
            for(size_t m = 0; m < n; m++){

                if(m==0){
                    cout << "x =  " << x[m] << endl;
                }
                if(m==1){
                    cout << "y =  " << x[m] << endl;
                }
                if(m==2){
                    cout << "z =  " << x[m] << endl;
                }
                if(m==3){
                    cout << "n =  " << x[m] << endl;
                }
                if(m==4){
                    cout << "m =  " << x[m] << endl;
                }
                

            }
            return x;
            
        }
        if(( rel_approx_err < 0.1)&&true_b){
            cout << "For Absolute Relative Approximate Error <0.1%, the number of iterations is: " << it << endl;
            true_b = false;

        }
        if( (rel_approx_err < 1)&& true_c){
            true_c = false;
            cout << "For Absolute Relative Approximate Error <1%, the number of iterations is: " << it << endl;
        }
    }
    throw runtime_error("Gauss-seidel did not converge.");
}

int main(){
    // vector<vector<double>> A = {{6,-2,1,-1,1},{2,9,-1,1,3},{1,1,5,1,-2},{2,1,-1,6,-1},{1,-1,2,-1,5}};
    // vector<double> b = {2,4,0,10,5};

    vector<vector<double>> A = {{2,1,-1,6,-1},{1,-1,2,-1,5},{1,1,5,1,-2},{6,-2,1,-1,1},{2,9,-1,1,3}};
    vector<double> b = {10,5,0,2,4};

    try{
        auto x=gauss_seidel(A,b,0.01,100);
        cout.setf(ios::fixed);
        cout.precision(4);
    }catch(const exception& e){cerr<< "Error: "<<e.what()<<"\n";}

}
//output will show the first 5 or less components of the solution, I could implement a function that shows the entire solution for any nxn system, but the TA told me not to.
//originally, system did not converge as the system was not diagonally dominant.
//I then implemented pivoting to rearrange the equations to create a diagnonally dominant augmented matrix for my system of equations.
//now my guassseidel function converges
//There is a condition to indicate whether or not the algorithm will converge or is converging
//Result:
// For Absolute Relative Approximate Error <1%, the number of iterations is: 8
// For Absolute Relative Approximate Error <0.1%, the number of iterations is: 10
// For Absolute Relative Approximate Error <0.01%, the number of iterations is: 12
// The Solution for your system of equations is: 
// x =  0.341942
// y =  -0.224464
// z =  0.098474
// n =  1.808
// m =  1.20893