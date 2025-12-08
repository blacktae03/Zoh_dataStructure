#include <bits/stdc++.h>
using namespace std;

int N;
char friends[3];
unordered_map<char, vector<char>> adj;
unordered_map<char, vector<int>> dist;
pair<int, char> ans = {INT_MAX, 'z'+1};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;
    cin >> friends[0] >> friends[1] >> friends[2];

    while (N--) {
        vector<char> tmp = {};
        char start; cin >> start;

        while (true) {
            char node; cin >> node;
            if (node == '$') break;
            tmp.push_back(node);
        }

        adj[start] = tmp;
    }

    for (char c = 'a'; c <= 'z'; c++) dist[c] = {-1, -1, -1};

    for (int i = 0; i < 3; i++) {
        queue<char> Q = {};
        char who = friends[i];
        Q.push(who);
        dist[who][i] = 0;
        
        while (!Q.empty()) {
            char cur = Q.front(); Q.pop();

            for (auto nxt : adj[cur]) {
                if (dist[nxt][i] >= 0) continue;
                Q.push(nxt);
                dist[nxt][i] = dist[cur][i] + 1;
            }
        }
    }

    for (char c = 'a'; c <= 'z'; c++) {
        char ans_node = c;
        int ans_time = *max_element(dist[c].begin(), dist[c].end());
        int cant = *min_element(dist[c].begin(), dist[c].end());
        
        if (cant == -1) continue;

        ans = min(ans, {ans_time + (ans_time-1)*2, ans_node});
    }
    
    if (ans.second > 'z') cout << "@\n-1";
    else cout << ans.second << '\n' << ans.first;
}