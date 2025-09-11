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

    // vector<vector<int>> V;
    // V.push_back({1, 2});
    // V.push_back({3, 4});
    // vector<int> t;
    // t.push_back(0);
    // t.push_back(1);
    // cout << t[0];
    // t.erase(t.begin());
    // cout << t[0];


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

    // vector<pair<int, pair<int, int>>> V;
    // V.push_back({2, {2,3}});
    // V.push_back({1, {2,3}});
    // V.push_back({1, {3,3}});

    // sort(V.begin(), V.end());

    // for (auto p : V) {
    //     cout << p.first << ' ' << p.second.first << ' ' << p.second.second << '\n';
    // }
    double s = 3+4+5;
    s/=2;
    double area = s;
    area *= s - 3;
    area *= s - 4;
    area *= s - 5;
    area = sqrt(area);
    cout << area << '\n';


    for (int i = 0; i < 3; i++) {
        // int c1, c2;
        double asinParam = area * 2;
        asinParam /= 3;
        asinParam /= 4;

        cout << asinParam << '\n';
        // ans += V[i].R * V[i].R * (2*PI-theta[i]) / 2;
    }
}