#include <bits/stdc++.h>
using namespace std;

int N;
stack<int> Y[22], ans[22];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;
    
    int mx = INT_MIN, mn = INT_MAX;

    for (int i = 0; i < N; i++) {
        int height; cin >> height;
        mx = max(mx, height);
        mn = min(mn, height);

        while (height--) {
            int weight; cin >> weight;
            Y[i].push(weight);
        }
    }

    while (mx - mn > 1) {
        tuple<int, int, int> h8w8idxMAX = {INT_MIN, INT_MIN, INT_MIN};
        pair<int, int> h8idxMIN = {INT_MAX, INT_MAX};
        mn = INT_MAX, mx = INT_MIN;

        for (int i = 0; i < N; i++) {
            h8w8idxMAX = max(h8w8idxMAX, {Y[i].size(), Y[i].empty() ? 0 : Y[i].top(), i});
            h8idxMIN = min(h8idxMIN, {Y[i].size(), i});
        }
        
        // cout << "**" << get<1>(h8w8idxMAX) << "**" << '\n';
        Y[h8idxMIN.second].push(get<1>(h8w8idxMAX));
        Y[get<2>(h8w8idxMAX)].pop();

        for (int i = 0; i < N; i++) {
            int sz = Y[i].size();
            mn = min(mn, sz);
            mx = max(mx, sz);
        }
    }

    for (int i = 0; i < N; i++) {
        if (Y[i].empty()) ans[i].push(0);
        else {
            while (!Y[i].empty()) {
                ans[i].push(Y[i].top());
                Y[i].pop();
            }
        }
        while (!ans[i].empty()) {
            cout << ans[i].top() << ' ';
            ans[i].pop();
        }
        cout << '\n';
    }
}