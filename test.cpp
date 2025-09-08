#include <bits/stdc++.h>
using namespace std;

void change(int & a) {
    a = 5;
    return;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    // int c = 3;
    // change(c);
    // cout << c;

    // vector<int> V = {1,3,5,7,9};
    // set<int> S = {1,3,5,7,9};

    // int a = *lower_bound(V.begin(), V.end(), 6);
    // int b = *S.lower_bound(6);

    // cout << a << '\n' << b;

    vector<vector<int>> V;
    V.push_back({1, 2});
    V.push_back({3, 4});
    vector<int> t;
    t.push_back(0);
    t.push_back(1);
    cout << t[0];
    t.erase(t.begin());
    cout << t[0];


    // for (auto v : V) {
    //     for (auto num : v) {
    //         cout << num << ' ';
    //     }
    //     cout << '\n';
    // }

    // for (auto v : V[0]) {
    //     cout << v;
    //     cout << '\n';
    // }

}