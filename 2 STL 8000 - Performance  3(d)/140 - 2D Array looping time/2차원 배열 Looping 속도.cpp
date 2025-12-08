#include <bits/stdc++.h>
#include <chrono>

using namespace std;
using namespace chrono;

using in_secs = duration<double>;

#define N 100
#define B 50


int main() {
    system_clock time;
    in_secs diff_time;

    //  array< array<int, N >, N>  arr2d ;
    //  array< array< array<int, B >, B >, B>  arr3d ;
    int arr2d[N][N] ;
    int arr3d[B][B][B] ;

    int sum2d[N][N], lsum ;

    auto tbegin = time.now();
    for(int i=0; i< N ; ++i)
        for(int j = 0 ; j < N ; j++ )
            arr2d[i][j] = i*j + i + j + i*i ;

    auto tend = time.now();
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



    vector< vector<int> > vec2d ;
    vector<        int  > vec1d ;

    tbegin = time.now();
    for(int i=0; i< N ; ++i) {
        vec1d.clear() ;
        for(int j = 0 ; j < N ; j++ )
            vec1d.push_back( i*j + i + j + i*i ) ;
        vec2d.push_back( vec1d ) ;
    }
    tend = time.now();

    diff_time = tend - tbegin;
    cout << "\n for vector Looping time N " << diff_time.count() << endl;


    cout << "\n 각 Cell에서 좌우로 scan 하기 \n" ;
    tbegin = time.now();
    for(int i=0; i< N ; ++i) {
        for(int j = 0 ; j < N ; j++ ) {
            sum2d[i][j] = 0 ;
            for (int irow = 0 ; irow <= i ; irow++ ){
                    sum2d[i][j] += arr2d[irow][j]  ; }
            for (int jcol = 0 ; jcol <= j ; jcol++ ){
                    sum2d[i][j] += arr2d[i][jcol]  ; }
        }
    }
    tend = time.now();
    diff_time = tend - tbegin;
    cout << "\n for 2.5 차원  Looping time N " << diff_time.count() << endl;

    return 0;

} // end of main()
