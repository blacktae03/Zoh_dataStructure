#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second

int N, K;
bool brd[30][30];
pair<int, int> dist[30][30];
int dx[4] = {-1,0,1,0}, dy[4] = {0,1,0,-1}; // up right down left

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
   
    cin >> N >> K;
   
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) cin >> brd[i][j];
    for (int i = 0; i < N; i++) fill(dist[i], dist[i]+30, pair{-1, -1});
   
    queue<pair<int, int>> Q;
    dist[N-1][0] = {0, -1};

    if (!brd[N-2][0]) {
        Q.push({N-2, 0});
        dist[N-2][0] = {1, 0};
    }

    if (!brd[N-1][1]) {
        Q.push({N-1, 1});
        dist[N-1][1] = {1, 1};
    }

    while (!Q.empty()) {
        pair<int, int> cur = Q.front(); Q.pop();
        int time[4];
        int startdir = dist[cur.X][cur.Y].second;
        fill(time, time+4, dist[cur.X][cur.Y].first + 1 + K);
        time[startdir] -= K;
       
        for (int dir = startdir; dir < startdir+4; dir++) {
            int realdir = dir % 4;
            int nx = cur.X + dx[realdir];
            int ny = cur.Y + dy[realdir];
           
            if (nx < 0 || nx >= N || ny < 0 || ny >= N || brd[nx][ny]) continue; // out of bound or wall
            pair<int, int> nxtdist = {time[realdir], realdir};
            if (dist[nx][ny].first != -1 && nxtdist >= dist[nx][ny]) continue; // >= or > ?
            // if (dist[nx][ny].first > -1) continue;

            dist[nx][ny] = nxtdist;
            Q.push({nx, ny});
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << '|' << dist[i][j].first << ',' << dist[i][j].second << "| ";
        }
        cout << '\n';
    }

    cout << dist[0][N-1].first;
} 

// 5 2
// 0 0 0 0 0
// 1 0 0 0 0
// 0 0 0 0 0
// 0 1 1 1 0
// 0 0 0 0 0