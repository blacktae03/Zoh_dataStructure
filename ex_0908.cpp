#include <iostream>
#include <algorithm> // std::rotate_copy
#include <vector>
using namespace std;

int main() {
    vector<int> V {1,2,3,4,5,6,7};
    // for (auto n : V) cout << n;

    vector<int> test(7);
    rotate_copy(V.begin(), V.begin()+1, V.end(), test.begin()); // 반시계 방향으로 1칸 회전
    for (int n : test) cout << n << ' ';
    cout << '\n';

    vector<int> test2(7);
    rotate_copy(V.begin(), V.begin()+2, V.end(), test2.begin()); // 반시계 방향으로 2칸 회전
    for (int n : test2) cout << n << ' ';
    cout << '\n';

    vector<int> test3(7);
    rotate_copy(V.begin(), V.end()-1, V.end(), test3.begin()); // 시계 방향으로 1칸 회전
    for (int n : test3) cout << n << ' ';
    cout << '\n';
    
    vector<int> test4(9);
    rotate_copy(V.begin(), V.begin()+1, V.end(), test4.begin()); // 반시계 방향으로 1칸 회전
    for (int n : test4) cout << n << ' '; // V 보다 2칸 더 할당함. 뒤 두 칸은 0으로 채워짐.
    cout << '\n';
    
    vector<int> test5(1);
    rotate_copy(V.begin(), V.begin()+1, V.end(), test5.begin()); // 반시계 방향으로 1칸 회전
    for (int n : test5) cout << n << ' '; // V의 칸보다 적음. 반시계 방향으로 1칸 회전한 벡터의 첫 값만 저장됨.
    cout << '\n';
    
    vector<int> test6;
    rotate_copy(V.begin(), V.begin()+1, V.end(), test6.begin()); // 반시계 방향으로 1칸 회전
    for (int n : test6) cout << n << ' '; // 빈 벡터에서는 당연히 실행되지 않음.
    cout << '\n';

    // 빈 벡터에서 이 함수를 실행할 경우 아래 코드가 다 실행되지 않음.
    int a = 3;
    cout << a << '\n';
    vector<int> test7(7);
    rotate_copy(V.begin(), V.begin()+1, V.end(), test7.begin()); // 반시계 방향으로 1칸 회전
    for (int n : test7) cout << n << ' '; // 빈 벡터에서 코드를 실행한 후에는 정상적인 코드도 작동하지 않음.
    cout << '\n';

    for (int n : V) cout << n << ' ';
    cout << '\n';
}
