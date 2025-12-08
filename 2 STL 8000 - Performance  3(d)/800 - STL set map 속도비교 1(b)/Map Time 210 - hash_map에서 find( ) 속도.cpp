//
// 각종 자료구조별 검색시간 비교하기  (성공실패 모두 포함)
// 2022. 11월 11일에 3차 수정함.
// 2023. 12월에 hash_map 추가함


#include <bits/stdc++.h> ;
#include <hash_map>
using namespace std;
using namespace __gnu_cxx;
using namespace chrono;

int   simseed = 123495 ;

int simhash2(unsigned int x, int M) {
    x = x*x + simseed  ;
    if( x < 0 ) return(-1) ;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = ((x >> 16) ^ x) * 0x45d9f3b;
    x = (x >> 16) ^ x;
    return x%M;
} // random 수 만들기 함수

int main() {
    system_clock time;
    duration<double, milli> diff_time;
    system_clock::time_point tbegin, tend ;
    int fail=0, D  ;

    vector     <int>          ex1 ;
    hash_map   <int,int>      ex2 ; // 2023년 12월에 추가

    vector          <int>          Query;

    int N = 100000, rval ;
    int M = 100000 ; // random number 범위 N=M이면 약 50%가 find 성공
    D= 5 ; // 약 1/5, 20%를 탐색함.

    tbegin = time.now();
        for(int i=0; i< N ; ++i) {
            rval = simhash2(i, 100000) ;
            ex1.push_back( rval ) ;
            ex2[i]    =     rval   ;   // hash_map[ ]
            Query.push_back( i ) ;    // find( )에서 검색에 사용할 데이터를 미리 준비
        }
        random_shuffle( Query.begin(), Query.end() ) ; // 50%는 존재, 50%는 없고.


    tend = time.now();
    diff_time = tend - tbegin;
    cout << " 원소의 수 N = " << N << endl ;
    cout << " 자료 준비 시간 : " << diff_time.count() << endl;

    fail = 0 ;
    tbegin = time.now();
          for(int i=0; i< N/D ; ++i) {
            auto it1 = find( ex1.begin(), ex1.end(), Query[i] ) ;
            if( it1 == ex1.end()) fail++;
          }
    tend = time.now();
    diff_time = tend - tbegin;
    cout << "> find( random vector[]  )         : " << diff_time.count() <<" fail= " << fail <<endl;


    tbegin = time.now();
    fail=0 ;
          for(int i=0; i< N/D ; ++i)
            if( ex2.find(Query[i]) != ex2.end() ) { fail++ ;   }
    tend = time.now();
    diff_time = tend - tbegin;
    cout << "> hash_map ex2.find( Q )    : " << diff_time.count() << endl;
    return 0;


} // end of main()
