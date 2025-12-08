#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

ull N;
int K;
list<pair<bool, ull>> runs;

void split(ull pos) {
    ull cnt = 0;
    for (auto it = runs.begin(); it != runs.end(); ++it) {
        if (cnt + it->second > pos) {
            if (cnt == pos) return;
            ull left_len = pos - cnt;
            ull right_len = it->second - left_len;
            int val = it->first;
            it->second = left_len;
            runs.insert(next(it), {val, right_len});
            return;
        }
        cnt += it->second;
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> K;

    runs.push_back({0, N});

    for (int k = 0; k < K; ++k) {
        ull i, j;
        cin >> i >> j;
        split(i);
        split(j + 1);

        ull cnt = 0;
        for (auto & [val, len] : runs) {
            if (cnt + len - 1 < i) {
                cnt += len;
                continue;
            }
            if (cnt > j) break;

            val = !val;
            cnt += len;
        }

        for (auto it = runs.begin(); next(it) != runs.end();) {
            auto nxt = next(it);
            if (it->first == nxt->first) {
                it->second += nxt->second;
                runs.erase(nxt);
            } else {
                ++it;
            }
        }
    }

    ull R = 0, S = 0;
    for (auto [val, len] : runs) {
        if (val) {
            R++;
            S += len;
        }
    }
    cout << R << " " << S << "\n";
    return 0;
}
