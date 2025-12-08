#include <bits/stdc++.h>
#include <iostream>
#define  N  10

using namespace std ;

void show_array(  array< array<int, 3>, 16> Q ){ // self-explanatory
    int i,j,k ;
    i = j = 0 ;
    for( auto U : Q ){
        for( auto v : U ) {
            printf(" %3d", v) ;
            j++ ;
        }
        printf("\n") ;
        i++; j=0 ;
    }
    cout << '\n';
} // end of showit( )


array <array <int,3>, 16 > A {{ // EXTRA BRACES
  { 1, 16, 63},
  {11, 32, 50},
  { 3, 11,  7},
  {60, 32, 53},
  { 7, 16, 43},
  {56, 32,  6},
  {75,  3, 60},
  { 7, 16,  9},
  { 7, 54, 82},
  { 37, 37, 37},
  { 10, 888, 12},
  { 100, 100, 100},
  { 89, 1, 999},
  { 70, 70, 70},
}};

bool cmp (array<int, 3> a, array<int, 3> b) {
    return a[1] < b[1];
}

bool cmp2 (array<int, 3> a, array<int, 3> b) {
    return *min_element(a.begin(), a.end()) > *min_element(b.begin(), b.end());
}

int main() {
    sort( A.begin(), A.end()) ;
    show_array( A ) ;

    sort( A.begin(), A.end(), less<>()) ;
    show_array( A ) ;
    
    sort( A.begin(), A.end(), cmp) ;
    show_array( A ) ;

    sort( A.begin(), A.end(), cmp2) ;
    show_array( A ) ;
}