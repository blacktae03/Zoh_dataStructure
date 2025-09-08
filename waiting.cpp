#include <bits/stdc++.h>
using namespace std;

int N, k;
vector<vector<int>> waitroom;
vector<int> firstNums;

void chairSeperate(int idx) {
    vector<int> tmp(k);

    for (int j = 0; j < k; j++) {
        auto it = waitroom[idx].begin() + k;
        tmp[j] = *it;
        waitroom[idx].erase(it);
    }

    waitroom.push_back(tmp);
    rotate(waitroom.begin()+idx+1, waitroom.end()-1, waitroom.end());
    firstNums.push_back(waitroom[idx+1][0]);
    rotate(firstNums.begin()+idx+1, firstNums.end()-1, firstNums.end());
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> k;

    char com;
    int num;

    for (int i = 0; i < N; i++) {
        cin >> com >> num;
        
        int idx, idx2;

        if (com == '+') {
            if (waitroom.empty()) {
                waitroom.push_back({num});
                firstNums.push_back(num);
            }

            else {
                idx = lower_bound(firstNums.begin(), firstNums.end(), num) - firstNums.begin();
                if (!idx) firstNums[0] = num;
                idx -= idx ? 1 : 0;

                idx2 = lower_bound(waitroom[idx].begin(), waitroom[idx].end(), num) - waitroom[idx].begin();
                waitroom[idx].push_back(num);
                rotate(waitroom[idx].begin()+idx2, waitroom[idx].end()-1, waitroom[idx].end());

                if (waitroom[idx].size() == 2*k) chairSeperate(idx);
            }
        }

        else if (com == '-') {
            idx = lower_bound(firstNums.begin(), firstNums.end(), num) - firstNums.begin(); // idx가 end일 때 오류인가?
            
            if (binary_search(firstNums.begin(), firstNums.end(), num)) {
                waitroom[idx].erase(waitroom[idx].begin());
                if (waitroom[idx].empty()) {
                    waitroom.erase(waitroom.begin()+idx);
                    firstNums.erase(firstNums.begin()+idx);
                }
                else firstNums[idx] = waitroom[idx][0];
            }
            
            else if (idx > 0) {
                auto idx3 = lower_bound(waitroom[idx-1].begin(), waitroom[idx-1].end(), num); // idx3가 end일 때 runtime 에러일수도.
                if (binary_search(waitroom[idx-1].begin(), waitroom[idx-1].end(), num)) waitroom[idx-1].erase(idx3);
            }
        }
    }

    for (auto n : firstNums) cout << n << '\n';
}