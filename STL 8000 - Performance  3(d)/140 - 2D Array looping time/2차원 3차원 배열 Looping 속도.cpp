#include <bits/stdc++.h>
#include <chrono>

using namespace std;
using namespace chrono;

using in_secs = duration<double>;

#define N 5000
#define B 500

int arr2d[N][N] ;
int arr3d[B][B][B] ;   // 큰 배열은 반드시 외부 static + global로 잡아야 한다.

int main() {
    system_clock time;
    in_secs diff_time;

    chrono::system_clock::time_point tbegin, tend ;

    tbegin = time.now();
    for(int i=0; i< N ; ++i)
        for(int j = 0 ; j < N ; j++ )
            arr2d[i][j] = i*j + i + j + i*i ;

    tend = time.now();
    diff_time = tend - tbegin;
    cout << "\n 2D array Looping time N " << diff_time.count() << endl;


    tbegin = time.now();
    for(int i=0; i< B ; ++i)
        for(int j = 0 ; j < B ; j++ )
                for(int k = 0 ; k < B ; k++ )
                    arr3d[i][j][k] = k*i*j + i + j + i*i ;

    tend = time.now();
    diff_time = tend - tbegin;
    cout << "\n 3D array Looping time B " << diff_time.count() << endl;



    return 0;

} // end of main()
