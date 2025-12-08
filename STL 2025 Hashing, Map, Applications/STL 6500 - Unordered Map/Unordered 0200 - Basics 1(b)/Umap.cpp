// 반드시 C++17로 컴파일 해야 함.

#include <iostream>
#include <iomanip>
#include <unordered_map>   // 속도가 map<>보다 더 빠름. 진짜 map
using namespace std ;

unordered_map<int, int> m(2);

void insert(int a) {
   auto idx = m.bucket(a);
   if (m.bucket_size(idx) > 0) {
      const auto& key = m.begin(idx)->first;
      auto nh = m.extract(key);
      nh.key() = a;
      nh.mapped() = a;
      m.insert(move(nh));
   }
   else
      m.insert({a, a});
}

int main() {


    cout << " Unorderedmap 을 사용하는 방법 :  " ;

    for (int i = 0; i < 55 ; i++) {
      auto bc1 = m.bucket_count();
      cout << "\n i= " << i << ",  Bcount[]= " << bc1 ;
      insert(i);
      auto bc2 = m.bucket_count();
      if (bc1 != bc2) cout << "bc1 = " << bc1 << ", bc2 = " << bc2 << endl;
   }
}
