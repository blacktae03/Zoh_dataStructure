#include <bits/stdc++.h>
using namespace std;

int N, K1, K2;
unordered_map<char, vector<string>> func;
stack<queue<string>> ord;
vector<string> sqc;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> K1 >> K2;

    for (int i = 0; i < N; i++) {
        char name;
        string str;
        cin >> name;
        func[name] = {};
        
        do {
            cin >> str;
            func[name].push_back(str);
        } while (str != "$");
    }

    queue<string> Q;
    for (auto str : func['M']) Q.push("M-"+str);
    ord.push(Q);
    
    while (!ord.empty()) {
        if (sqc.size() >= 100000) {
            cout << "DEADLOCK\n";
            return 0;
        }

        string cur = ord.top().front();
        
        while (cur[2] != '$' && !isupper(cur[2])) {
            sqc.push_back(cur);
            ord.top().pop();
            cur = ord.top().front();
        }
        
        if (cur[2] == '$') ord.pop();
        else {
            ord.top().pop();
            queue<string> Q;
            string tmp = "";
            tmp += cur[2];
            tmp += '-';
            for (auto str : func[cur[2]]) Q.push(tmp+str);
            ord.push(Q);
        }
    }

    // for (auto str : sqc) cout << str << ' ';
    // cout << '\n';

    int realK1 = (K1 > 0 ? K1-1 : sqc.size()+K1);
    cout << ((realK1 < 0 || realK1 >= sqc.size()) ? "NONE" : sqc[realK1]) << '\n';
    int realK2 = (K2 > 0 ? K2-1 : sqc.size()+K2);
    cout << ((realK2 < 0 || realK2 >= sqc.size()) ? "NONE" : sqc[realK2]) << '\n';
}