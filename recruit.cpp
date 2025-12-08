#include <bits/stdc++.h>
using namespace std;

int N, K;
vector<set<pair<int, int>, greater<>>> grad(1010);
vector<string> univ;
vector<tuple<int, int, int, int, int, int>> ans; // idx, size, sum, tscore, tid, gradidx

bool cmp (tuple<int, int, int, int, int, int> a, tuple<int, int, int, int, int, int> b) {
    if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b);
    if (get<1>(a) != get<1>(b)) return get<1>(a) > get<1>(b);
    if (get<2>(a) != get<2>(b)) return get<2>(a) > get<2>(b);
    if (get<3>(a) != get<3>(b)) return get<3>(a) > get<3>(b);
    return get<4>(a) > get<4>(b);
    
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
            int gradidx = -1;
            for (auto st : grad) {
                gradidx++;
                if (st.size() < K) continue;
                int idx = 0;
                int sz = st.size(), sm = 0;
                for (auto [tscore, tid] : st) sm += tscore;
                for (auto [tscore, tid] : st) ans.push_back({idx++, sz, sm, tscore, tid, gradidx});
            }

            sort(ans.begin(), ans.end(), cmp);

            for (int i = id-1; i < score; i++) {
                if (i >= ans.size()) break;
                cout << get<4>(ans[i]) << ' ';
                grad[get<5>(ans[i])].erase({get<3>(ans[i]), get<4>(ans[i])});
            }
            cout << '\n';

            ans.clear();
            continue;
        }

        else if (!binary_search(univ.begin(), univ.end(), code)) univ.push_back(code);

        int idx = find(univ.begin(), univ.end(), code) - univ.begin();

        grad[idx].insert({score, id});
    }
}