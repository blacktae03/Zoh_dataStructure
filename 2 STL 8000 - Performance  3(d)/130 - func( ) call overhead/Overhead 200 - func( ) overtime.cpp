#include <bits/stdc++.h>
#include <chrono>
#define N  10000000

using namespace std;
using namespace chrono;
using in_secs = duration<double,milli>;
typedef duration<double, milli> Milsec ;

long myfunc( long i) {
    long my ;
    my = i*i *(i + i%111) + i - 2 ;
    return( my ) ;
}

int main() {
    system_clock time;
    in_secs diff_time;
    system_clock::time_point tbegin, tend ;
    Milsec ctime, ftime ;
    long my ;

    cout << "\n> 반복 횟수 N = " << N << endl ;
    tbegin = time.now();
    for(int i=0 ; i< N ; ++i ) {
        my = i*i *(i + i%111) + i - 2 ;
    }
    tend  = time.now();
    ctime = duration_cast<Milsec>(tend -tbegin);
    cout << "\n> 코드 계산 시간 : " << ctime.count() ;

    tbegin = time.now();
    long wout ;
      for(int i=1; i<= N ; ++i)  {
          wout = myfunc(i) ;
       }
    tend = time.now();
    ftime = duration_cast<Milsec>(tend -tbegin);
    cout << "\n> 함수 계산 시간 : " << ftime.count() ;



} // end of main()
