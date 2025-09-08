#include <bits/stdc++.h>
using namespace std;

int N, k, chair = -1;
vector<int> waitroom[10010];
vector<int> firstNums;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> k;

    for (int i = 0; i < N; i++) {
        char com;
        int num;
        cin >> com >> num;

        if (com == '+') {
            if (chair < 0) {
                waitroom[0].push_back(num);
                chair++;
                firstNums.push_back(num);
            }

            else {
                int idx = lower_bound(firstNums.begin(), firstNums.end(), num) - firstNums.begin();
                if (idx) {
                    auto idx2 = lower_bound(waitroom[idx-1].begin(), waitroom[idx-1].end(), num);
                    while (idx2 != waitroom[idx-1].end()) {
                        swap(num, *idx2);
                        idx2++;
                    }

                    waitroom[idx-1].push_back(num);

                    if (waitroom[idx-1].size() == 4) {
                        rotate(waitroom[idx], waitroom[chair+1], waitroom[chair+2]); // 이거 쓰려면 vector<vector<int>>로 바꿔야할 듯 ㅠㅠ.. 고생하겠구만..
                        firstNums.push_back(waitroom[idx-1][2]);
                        rotate(firstNums.begin()+idx, firstNums.end()-1, firstNums.end());
                        waitroom[idx].push_back(waitroom[idx-1][2]);
                        waitroom[idx].push_back(waitroom[idx-1][3]);
                        waitroom[idx-1].erase(waitroom[idx-1].begin()+2);
                        waitroom[idx-1].erase(waitroom[idx-1].begin()+3);
                        chair++;
                    }
                }

                else { // 맨 앞자리에 넣어야 할 때
                    waitroom[0].push_back(num);
                    rotate(waitroom[0].begin(), waitroom[0].end()-1, waitroom[0].end());

                    idx = 1;

                    if (waitroom[idx-1].size() == 4) {
                        rotate(waitroom[idx], waitroom[chair+1], waitroom[chair+2]);
                        firstNums.push_back(waitroom[idx-1][2]);
                        rotate(firstNums.begin()+idx, firstNums.end()-1, firstNums.end());
                        waitroom[idx].push_back(waitroom[idx-1][2]);
                        waitroom[idx].push_back(waitroom[idx-1][3]);
                        waitroom[idx-1].erase(waitroom[idx-1].begin()+2);
                        waitroom[idx-1].erase(waitroom[idx-1].begin()+3);
                        chair++;
                    }
                }
            }
        }
    }

    for (int i = 0; i < N; i++) {
        if (waitroom[i].empty()) break;
        for (auto n : waitroom[i]) cout << n << ' ';
        cout << '\n';
    }
}