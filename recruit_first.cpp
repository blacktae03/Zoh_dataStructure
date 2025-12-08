#include <bits/stdc++.h>
using namespace std;

int N, K;
vector<pair<string, pair<int, int>>> grad; // 2차원 벡터로 만들어서 size, sum으로 정렬해야 할 듯.
unordered_map<string, pair<int, int>> univCntSum;
vector<string> univ;

bool cmp (pair<string, pair<int, int>> a, pair<string, pair<int, int>> b) {
    if (a.first == b.first) return a > b;
    return univCntSum[a.first] > univCntSum[b.first];
}   

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> K;

    while(N--) {
        string code;
        int id, score;
        cin >> code >> id >> score;

        if (code == "POP") {
            sort(grad.begin(), grad.end(), cmp);
            
            for (int i = id; i <= score; score--) {
                string tc = grad[i].first;
                int ts, ti;
                tie(ts, ti) = grad[i].second;
                cout << ti << ' ';
                univCntSum[tc].second -= ti;
                univCntSum[tc].first--;
            }
            cout << '\n';
            continue;
        }

        else if (binary_search(univ.begin(), univ.end(), code)) {
            univCntSum[code].first++;
            univCntSum[code].second += score;
        }
        
        else {
            univCntSum[code] = {1, score};
            univ.push_back(code);
        }

        grad.push_back({code, {score, id}});
        // if (univCntSum[code])
    }
}