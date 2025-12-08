#include <bits/stdc++.h>
using namespace std;

map<set<int>, set<int, greater<int>>> M;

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
                    M[tmp].insert(num);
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
                    auto ans = M.find(tmp);
                    if (ans == M.end()) cout << "None";
                    else for (auto a : ans->second) cout << a << ' ';
                    cout << '\n';
                    break;
                }

                tmp.insert(num);
            }
        }
    }
}