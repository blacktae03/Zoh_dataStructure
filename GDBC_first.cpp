#include <bits/stdc++.h>
using namespace std;

map<int, set<int>> M;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    while (true) {
        string cmd; cin >> cmd;

        if (cmd == "$") break;

        else if (cmd == "R") {
            set<int> tmp;

            while (true) {
                int num;
                cin >> num;

                if (num < 0) {
                    M[num] = tmp;
                    break;
                }

                tmp.insert(num);
            }
        }

        else if (cmd == "Q") {
            set<int> tmp;

            while (true) {
                int num;
                cin >> num;

                if (!num) {
                    set<int, greater<int>> ans;

                    for (auto [k, v] : M) if (v == tmp) ans.insert(k);

                    if (ans.empty()) cout << "None";
                    else for (auto a : ans) cout << a << ' ';
                    cout << '\n';
                    break;
                }

                tmp.insert(num);
            }
        }
    }
}