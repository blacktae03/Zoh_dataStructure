#include <bits/stdc++.h>
#define allout(MSG,X)   std::cout<<"\n"<<MSG<<"\n";for(auto w:X)std::cout<<w<<", "
using namespace std ;

int main() {

    array<int, 5> arr1 = { 11, 12, 13, 14, 15 };
    array<int, 5> my ;
    int you[5] ;

    cout << "t1. " << arr1.at(2) << endl; // exception 처리 기능 가지고 있음. 코드가 죽어버리지 않음. 안전함.
    cout << "t2. " <<arr1[2] << endl;  // C-style
    cout << "t3. " <<arr1.front() << endl; // == *arr1.begin()
    cout << "t4. " <<arr1.back() << endl; // == *(arr1.end()-1)

    int* pData = arr1.data();
    cout << "t5. " <<pData[3] << endl;

    allout("�ʱ�ȭ ������ �� my ", my ) ;
    allout("�ʱ�ȭ ������ �� you", you ) ;

    cout << "\n at(0)= " << my.at(0) << endl;
    cout << "\n my[0]= " << my[0] << endl;
    return 0;
}


