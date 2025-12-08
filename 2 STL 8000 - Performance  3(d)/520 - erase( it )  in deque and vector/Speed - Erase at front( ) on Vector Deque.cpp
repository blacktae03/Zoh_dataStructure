// 수행시간 측정하는 함수

#include <functional>  // 이걸 사용해야 function을 변수로 넘길 수 있어요.
#include <bits/stdc++.h>
#include <random>
#define  allout(MSG,X)   std::cout<<"\n"<<MSG<<" ";for(auto w:X)std::cout<<w<<", "
using namespace std ;

#define Lsize 5
#define N    100000   //

vector <int> Vec1, Vec2 ;
deque  <int> Deq1, Deq2 ;


void Prepare( ){

    for(int i = 0 ; i < N; i++ ) {
           Vec1.push_back( i+1 )  ;
           Vec2.push_back( i+1 )  ;
           Deq1.push_back( i+1 )  ;
           Deq2.push_back( i+1 )  ;
    }

}

void Vec_front_swap( ){
     for(int i = 0 ; i < N-2; i++ ) {
           Vec1.erase( Vec1.begin() )  ;
    }
}

void Vec_back_swap( ){
     for(int i = 0 ; i < N-2; i++ ) {
           Vec2.erase( Vec2.end()-1 )  ;
    }
}

void Deq_front_swap( ){
     for(int i = 0 ; i < N-2; i++ ) {
           Deq1.erase( Deq1.begin() )  ;
    }
}

void Deq_back_swap( ){
     for(int i = 0 ; i < N-2; i++ ) {
           Deq2.erase( Deq2.end()-1 )  ;
    }
}


double Time_Check( string MSG, function <void ( )> target, int w ){
    chrono::system_clock::time_point mybegin, myend ;
    chrono::duration<double> sec ;
    double tsec ;

	mybegin = chrono::system_clock::now();
        target( );  // 측정할 함수
	myend   = chrono::system_clock::now() ;
	sec = myend - mybegin ;

    tsec = sec.count() ;
    cout << "\n" << MSG << ": " << tsec << endl;
    return( tsec ) ;
} // end of Time_Check( )

int main(){

    Prepare( ) ;

    Time_Check( "Vector erase from front :" ,  Vec_front_swap, 0 ) ;

    Time_Check( "Deque erase from front  :" ,  Deq_front_swap, 0 ) ;

    Time_Check( "Vector erase from back :" ,  Vec_back_swap, 0 ) ;

    Time_Check( "Deque erase from back  :" ,  Deq_back_swap, 0 ) ;


	return 0;
}
