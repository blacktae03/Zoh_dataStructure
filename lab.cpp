#include <bits/stdc++.h>
using namespace std;

int N, K, ord[5], score;
map<tuple<int, int, int, int, int>, string, greater<>> labGrade;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N >> K;

    for (int i = 0; i < 5; i++) cin >> ord[i];

    while (N--) {
        string name; cin >> name;
        int data[6] = {0,};
        data[3] = 100, data[4] = 0;
        for (int i = 0; i < K; i++) {
            cin >> score;
            if (score) {
                data[1]++;
                if (score == 100) data[5]++;
                data[3] = min(data[3], score);
            }
            data[4] = max(data[4], score);
            data[2] += score;
        }

        labGrade[{data[ord[0]], data[ord[1]], data[ord[2]], data[ord[3]], data[ord[4]]}] = name;
    }

    for (auto who : labGrade) cout << who.second << '\n';
}