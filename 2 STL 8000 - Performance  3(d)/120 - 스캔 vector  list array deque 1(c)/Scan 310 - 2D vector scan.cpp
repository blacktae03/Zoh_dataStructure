#include <bits/stdc++.h>
#include <chrono>

using namespace std;
using namespace chrono;

using in_secs = duration<double>;

#define N 1000
vector< vector<int> > vec2d ;
vector<        int  > vec1d ;


int main() {
    system_clock time ;
    in_secs diff_time;
    chrono::system_clock::time_point tbegin, tend ;



    for(int count = 0 ; count <= 10 ; count ++ )    {
        vec2d.clear() ;
        tbegin = time.now();
        for(int i=0; i< N*count ; ++i) {
            vec1d.clear() ;
            for(int j = 0 ; j < N ; j++ )
                vec1d.push_back( i*j + i + j + i*i ) ;
            vec2d.push_back( vec1d ) ;
        }
        tend = time.now();

        diff_time = tend - tbegin;
        cout << "\n Steps:  " << N*count  ;
        cout << " - Vector Creation time " << diff_time.count() << endl;

    }

    return 0;

} // end of main()
