#include <bits/stdc++.h>
using namespace std;

int N, K;
queue<pair<int, int>> C[104];
int waitTime[104];

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> K;

    while (N--) {
        int id, time;
        cin >> id >> time;

        auto minWaitIter = min_element(waitTime, waitTime+K);
        int minWait = *minWaitIter, idx = minWaitIter-waitTime;

        C[idx].push({id, time});
        waitTime[idx] += time;
    }

    while (true) {
        int dummy, minWait = INT_MAX;

        for (int i = K-1; i >= 0; i--) {
            if (C[i].empty()) continue;
            minWait = min(minWait, C[i].front().second);
        }

        bool notEmptyQueueExists = false;
        for (int i = K-1; i >= 0; i--) {
            if (C[i].empty()) continue;
            notEmptyQueueExists = true;
            C[i].front().second -= minWait;
            if (C[i].front().second == 0) {
                cout << C[i].front().first << '\n';
                C[i].pop();
            }
        }

        if (!notEmptyQueueExists) break;
    }
}