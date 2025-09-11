#include <functional>  // 이걸 사용해야 function을 변수로 넘길 수 있어요.
#include <bits/stdc++.h>
#include <string>
#include <random>
#define  allout(MSG,X)   std::cout<<"\n"<<MSG<<" ";for(auto w:X)std::cout<<w<<", "
using namespace std ;

#define Lsize 8       // 크기를 2배씩  늘임.
long    N[ Lsize ] = { 1000000, 2000000, 4000000, 8000000, 16000000, 32000000, 64000000, 128000000 } ;
vector  <float>    V[ Lsize ] ;
vector  <float>    U[ Lsize ] ;
int     Gindex ;

void vector_swap( ){
    swap( V[ Gindex ], U[Gindex ] ) ;

}

void vector_mem_swap( ){
    V[ Gindex ].swap( U[Gindex ] ) ;
}

double Time_Check( string MSG, function <void ( )> target, int w  ){
    chrono::system_clock::time_point mybegin, myend ;
    chrono::duration<double,milli> msec ;
    double tsec ;

	mybegin = chrono::system_clock::now();
        target( );  // 측정할 함수
	myend   = chrono::system_clock::now() ;
	msec = myend - mybegin ;

    tsec = msec.count() ;
    return( tsec ) ;
}


void set_vector(){    // 실험용 float vector 배열을 만듬.
    std::random_device rd;
    std::mt19937 e2(rd());
    std::uniform_real_distribution   <> dist(0, 10);


    float fval ;
    for(int lindex =0 ; lindex < Lsize ; lindex++) {
        for(long i=0; i < N[lindex] ; i++){
            fval = dist(e2) ;
            V[ lindex ].push_back( fval ) ;
            U[ lindex ].push_back( fval ) ;
        }
        printf(" \n Size of float vector[%2d]= %8d",  lindex, N[lindex] ) ;
    } // end of for i
} // end of set_vector( )

int main(){

    int lx ;  // control parameter
    double tpass, prepass, tratio ;
    string msg ;

    set_vector( ) ;

    printf("\n\n swap( vector1[N], vector2[N] ) 시간 \n") ;
    for( Gindex=0 ; Gindex <= Lsize-1; Gindex++ ){
         msg="vector[" + to_string(Gindex) + "] swapping : " ;
         tpass = Time_Check( msg,  vector_swap, Gindex ) ;
         if( Gindex == 0 ) prepass = tpass ;
         tratio = tpass / prepass ;
         printf("\n N=%10d, Time=%9.3f,  ratio= %5.3f", N[Gindex], tpass, tratio ) ;
         prepass = tpass ;

    }

    printf("\n\n vector1.swap( vector2[i] ] ) 시간 \n") ;
    for( Gindex=0 ; Gindex <= Lsize-1; Gindex++ ){
         msg="vector[" + to_string(Gindex) + "] swapping : " ;
         tpass = Time_Check( msg,  vector_mem_swap, Gindex ) ;
         if( Gindex == 0 ) prepass = tpass ;
         tratio = tpass / prepass ;
         printf("\n N=%10d, Time=%9.3f,  ratio= %5.3f", N[Gindex], tpass, tratio ) ;
         prepass = tpass ;

    }


	return 0;
}
