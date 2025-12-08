#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    priority_queue<pair<int, char>> max_heap;

    max_heap.push({80, 'A'});
    max_heap.push({17, 'B'});
    max_heap.push({60, 'C'});
    max_heap.push({5, 'D'});
    max_heap.push({44, 'E'});
    max_heap.push({50, 'F'});

    while (!max_heap.empty()) {
        cout << max_heap.top().first << ' ' << max_heap.top().second << '\n';
        if (max_heap.top().first >= 10) max_heap.push({max_heap.top().first / 2, max_heap.top().second});
        max_heap.pop();
    }

    priority_queue<pair<int, char>, vector<pair<int, char>>, greater<pair<int, char>>> min_heap;

    min_heap.push({80, 'A'});
    min_heap.push({17, 'B'});
    min_heap.push({60, 'C'});
    min_heap.push({5, 'D'});
    min_heap.push({44, 'E'});
    min_heap.push({50, 'F'});

    while (!min_heap.empty()) {
        cout << min_heap.top().first << ' ' << min_heap.top().second << '\n';
        if (min_heap.top().first >= 10) min_heap.push({min_heap.top().first / 2, min_heap.top().second});
        min_heap.pop();
    }
}