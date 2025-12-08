#include <bits/stdc++.h>
using namespace std;
#define PLAY 3

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    list<int> L;

    for (int i = 1; i <= 10; i++) L.push_back(i);

    for (int i = 0; i < PLAY; i++) {
        auto it = L.begin(); // 6번째 주소를 저장할 변수
        advance(it, 6);
        auto it2 = L.begin(); // 4번째 주소를 저장할 변수
        advance(it2, 4);
        L.splice(it, L, L.begin(), it2); // list L의 it(6번째) 자리에 L.begin()부터 it2(4번째)까지의 자료를 삽입.

        for (auto n : L) cout << n << ' ';
        cout << '\n';
    }
}