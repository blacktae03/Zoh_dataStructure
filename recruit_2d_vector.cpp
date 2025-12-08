#include <bits/stdc++.h>
using namespace std;

int N, K, kind;
vector<map<int, int, greater<>>> grad(1000); // 2차원 벡터로 만들어서 size, sum으로 정렬해야 할 듯.
// unordered_map<string, pair<int, int>> univCntSum;
vector<string> univ;
vector<tuple<int, int, int, int, int, int>> ans; // idx, size, sum, tscore, tid
// 그니까 굳이 grad를 정렬할 필요는 없음.  accumulate 써. (for문)
// 그리고 univ.find(code) - univ.begin() 해서 grad[]의 index로 사용하고, 거기에 점수랑 아이디 넣어.
// 그리고 POP 할 때마다 다 넣고 sort해서 그냥 할 거 다 해. 그 다음에 없애. 뭘로 없애 get<1>(ans[i])

bool cmp (tuple<int, int, int, int, int, int> a, tuple<int, int, int, int, int, int> b) {
    if (get<0>(a) != get<0>(b)) return get<0>(a) < get<0>(b); // 오름차순
    if (get<1>(a) != get<1>(b)) return get<1>(a) > get<1>(b); // 내림차순
    return get<2>(a) > get<2>(b); // 내림차순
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
            // sort(grad.begin(), grad.end(), cmp); // cmp 수정

            int gradidx = -1;
            for (auto mp : grad) {
                gradidx++;
                if (mp.size() < K) continue;
                int idx = 0;
                int sz = mp.size(), sm = 0;
                for (auto [tscore, tid] : mp) sm += tscore;
                for (auto [tscore, tid] : mp) ans.push_back({idx++, sz, sm, tscore, tid, gradidx});
            }

            sort(ans.begin(), ans.end(), cmp); // greater 말고 cmp 수정

            for (auto tp : ans) cout << get<0>(tp) << ' ' << get<1>(tp) << ' ' << get<2>(tp) << ' ' << get<3>(tp) << ' ' << get<4>(tp) << ' ' << get<5  >(tp) << '\n';

            for (int i = id-1; i < score; i++) {
                if (i >= ans.size()) break;
                cout << "**" << get<4>(ans[i]) << "**" << ' ';
                grad[get<5>(ans[i])].erase(get<3>(ans[i])); // POP
            }
            cout << '\n';

            ans.clear();
            continue;
        }

        else if (!binary_search(univ.begin(), univ.end(), code)) {
            univ.push_back(code);
            // grad.push_back({});
            // cout << "INSERT: " << code << '\n';
        }
            // // univCntSum[code].first++;
            // univCntSum[code].second += score;

        int idx = find(univ.begin(), univ.end(), code) - univ.begin();

        grad[idx][score] = id;
        // if (univCntSum[code])
    }
}