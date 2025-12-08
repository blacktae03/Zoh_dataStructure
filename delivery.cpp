#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second
#define INIT 1'000'000'000

int N, K;
bool brd[30][30];
array<int, 4> dist[30][30];
int dx[4] = {-1,0,1,0}, dy[4] = {0,1,0,-1}; // up right down left

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
   
    cin >> N >> K;
    
    array<int, 4> init = {INIT, INIT, INIT, INIT};
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) cin >> brd[i][j];
    for (int i = 0; i < N; i++) fill(dist[i], dist[i]+30, init);
   
    queue<pair<int, int>> Q;
    pair<int, int> start = {N-1, 0};
    Q.push(start);
    dist[start.X][start.Y] = {0, 0, 0, 0};

    while (!Q.empty()) {
        pair<int, int> cur = Q.front(); Q.pop();
        array<int, 4> curdist = dist[cur.X][cur.Y];
       
        for (int dir = 0; dir < 4; dir++) {
            int nx = cur.X + dx[dir];
            int ny = cur.Y + dy[dir];
            // int ndist = curdist[dir] == INIT ? *min_element(curdist.begin(), curdist.end()) + 1 + K : curdist[dir] + 1;
            int ndist = min(curdist[dir]+1, *min_element(curdist.begin(), curdist.end()) + 1 + K);
            
            if (nx < 0 || nx >= N || ny < 0 || ny >= N || brd[nx][ny]) continue;
            if (ndist >= dist[nx][ny][dir]) continue;

            dist[nx][ny][dir] = ndist;
            Q.push({nx, ny});
        }
    }

    int ans = *min_element(dist[0][N-1].begin(), dist[0][N-1].end());
    if (ans == INIT) ans = -1;
    cout << ans;
}