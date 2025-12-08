#include <iostream>
#include <array>
#include <algorithm>

#define  pout(MSG,X)  cout<<"\n"<<MSG<< X << "\n" ;
#define  SKIP  cout<<"\n"
using namespace std ;


int main() {
   array<double, 6> my { 3.14, 3.15, 3.16, 3.17, 3.18, 3.1867 }; // 꼭 사이즈를 넣어야 함.

   pout ( " my.begin( ) = ", my.begin( ) ) ;
   pout ( " * my.begin( ) = ", *my.begin( ) ) ;
   pout ( " my.end( ) = ", my.end( ) ) ;
   pout ( " * my.end( ) = ", *my.end( ) ) ; // end는 배열의 끝 칸의 뒤 칸.
   pout ( " my.end( )-my.begin() = ", my.end( )- my.begin() ) ;
   pout ( " * (my.end( )-1) = ", *(my.end( )-1) ) ; // end-1의 주소값이 맨 뒤 칸의 주소값.
   pout ( " my.back()  = ", my.back()   ) ;


   for (auto it = my.rbegin(); it != my.rend(); it++) cout << *it << ' ';
}