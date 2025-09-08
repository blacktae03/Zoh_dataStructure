#include <bits/stdc++.h>
using namespace std;

int N, k;
vector<vector<int>> waitroom;
vector<int> firstNums;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> k;

    for (int i = 0; i < N; i++) {
        char com;
        int num;
        cin >> com >> num;
        // cout << com << '-' << num << '\n'; 

        if (com == '+') { // 더하기 구현 완료
            if (waitroom.empty()) {
                waitroom.push_back({num});
                firstNums.push_back(num);
            }

            else {
                int idx = lower_bound(firstNums.begin(), firstNums.end(), num) - firstNums.begin();
                if (idx) {
                    int idx2 = lower_bound(waitroom[idx-1].begin(), waitroom[idx-1].end(), num) - waitroom[idx-1].begin();
                    // while (idx2 != waitroom[idx-1].end()) {
                    //     swap(num, firstNums[idx]2);
                    //     idx2++;
                    // }

                    waitroom[idx-1].push_back(num);
                    rotate(waitroom[idx-1].begin()+idx2, waitroom[idx-1].end()-1, waitroom[idx-1].end());

                    if (waitroom[idx-1].size() == 2*k) {
                        vector<int> tmp;
                        for (int j = 0; j < k; j++) {
                            auto it = waitroom[idx-1].begin() + k;
                            tmp.push_back(*it);
                            waitroom[idx-1].erase(it);
                        }
                        // waitroom.push_back({waitroom[idx-1][2], waitroom[idx-1][3]});
                        waitroom.push_back(tmp);
                        rotate(waitroom.begin()+idx, waitroom.end()-1, waitroom.end()); // 이거 쓰려면 vector<vector<int>>로 바꿔야할 듯 ㅠㅠ.. 고생하겠구만..
                        firstNums.push_back(waitroom[idx][0]);
                        rotate(firstNums.begin()+idx, firstNums.end()-1, firstNums.end());

                        // chair++;
                    }
                }
                
                else { // 맨 앞자리에 넣어야 할 때
                    waitroom[0].push_back(num);
                    rotate(waitroom[0].begin(), waitroom[0].end()-1, waitroom[0].end());
                    firstNums[0] = num;
                    
                    idx = 1;
                    
                    if (waitroom[idx-1].size() == 2*k) {
                        vector<int> tmp;
                        for (int j = 0; j < k; j++) {
                            auto it = waitroom[idx-1].begin() + k;
                            tmp.push_back(*it);
                            waitroom[idx-1].erase(it);
                        }
                        // waitroom.push_back({waitroom[idx-1][2], waitroom[idx-1][3]});
                        waitroom.push_back(tmp);
                        rotate(waitroom.begin()+idx, waitroom.end()-1, waitroom.end()); // 이거 쓰려면 vector<vector<int>>로 바꿔야할 듯 ㅠㅠ.. 고생하겠구만..
                        firstNums.push_back(waitroom[idx][0]);
                        rotate(firstNums.begin()+idx, firstNums.end()-1, firstNums.end());
    
                        // chair++;
                    }
                }
            }
        }

        else { // 빼기
            auto idx = lower_bound(firstNums.begin(), firstNums.end(), num) - firstNums.begin();
            
            if (num == firstNums[idx]) {
                waitroom[idx].erase(waitroom[idx].begin());
                if (waitroom[idx].empty()) {
                    waitroom.erase(waitroom.begin()+idx);
                    firstNums.erase(firstNums.begin()+idx);
                }
                else firstNums[idx] = waitroom[idx][0];
            }

            else {
                auto idx2 = lower_bound(waitroom[idx-1].begin(), waitroom[idx-1].end(), num);
                if (num == *idx2) waitroom[idx-1].erase(idx2);
            }
        }

        // for (auto n : waitroom[0]) cout << n << ' ';
        // cout << '\n';
    }

    // for (int i = 0; i < N; i++) {
    //     if (waitroom[i].empty()) break;
    //     for (auto n : waitroom[i]) cout << n << ' ';
    //     cout << '\n';
    // }
    // cout << '\n';

    // for (auto n : firstNums) cout << n << ' ';
    // cout << *lower_bound(firstNums.begin(), firstNums.end(), 9); lower_bound는 크거나 같은 최초 iter 반환
    for (auto n : firstNums) cout << n << '\n';
}
// 10 2
// + 10
// + 19
// + 8
// + 12
// + 21
// + 33
// + 99
// + 101
// + 1
// + 2