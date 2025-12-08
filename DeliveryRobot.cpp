#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second
// 왜 86이지 미치겟네

int N, K;
bool brd[30][30];
pair<int, array<bool, 4>> dist[30][30];
int dx[4] = {-1,0,1,0}, dy[4] = {0,1,0,-1}; // up right down left

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
   
    cin >> N >> K;
   
    pair<int, array<bool, 4>> init = {INT_MAX, {false, false, false, false}};
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) cin >> brd[i][j];
    for (int i = 0; i < N; i++) fill(dist[i], dist[i]+30, init);
   
    queue<pair<int, int>> Q;
    Q.push({N-1, 0});
    dist[N-1][0] = {0, {true, true, true, true}};

    while (!Q.empty()) {
        pair<int, int> cur = Q.front(); Q.pop();
        int nxtdist[4];
        fill(nxtdist, nxtdist+4, dist[cur.X][cur.Y].first + 1);
        for (int i = 0; i < 4; i++) nxtdist[i] += dist[cur.X][cur.Y].second[i] ? 0 : K;
       
        for (int dir = 0; dir < 4; dir++) {
            int nx = cur.X + dx[dir];
            int ny = cur.Y + dy[dir];
           
            if (nx < 0 || nx >= N || ny < 0 || ny >= N || brd[nx][ny]) continue; // out of bound or wall
            if (nxtdist[dir] > dist[nx][ny].first) continue; // >= or > ? dist[nx][ny].first != -1 && 

            if (nxtdist[dir] < dist[nx][ny].first) dist[nx][ny] = {nxtdist[dir], {false, false, false, false}}; // 시간 더 작으면 초기화 dist[nx][ny].first == -1 ||
            dist[nx][ny].second[dir] = true; // 내가 지금 방향으로 도달했을 때 계산한 시간이 작거나 같으면 내 방향 true로 바꾸기
            Q.push({nx, ny});
        }
    }

    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            cout << '|' << (dist[i][j].first == INT_MAX ? -1 : dist[i][j].first) << ',' << dist[i][j].second[0] << dist[i][j].second[1] << dist[i][j].second[2] << dist[i][j].second[3] << "| ";
        }
        cout << '\n';
    }

    cout << (dist[0][N-1].first == INT_MAX ? -1 : dist[0][N-1].first);
}

// 5 2
// 0 0 0 0 0
// 1 0 0 0 0
// 0 0 0 0 0
// 0 1 1 0 0
// 0 0 0 0 0


// 9 2
// 0 0 0 1 1 1 1 1 1 0
// 0 1 0 1 1 1 1 1 1 0
// 0 1 0 1 1 1 1 1 1 0
// 0 1 0 1 1 1 1 1 1 0
// 0 1 0 1 1 1 1 1 1 0
// 0 1 0 0 0 0 0 0 0 0 위쪽 길 : 29, 오른쪽 길 : 29 
// 0 1 1 1 1 1 1 1 1 0
// 0 1 0 0 0 1 0 0 0 0
// 0 1 0 1 0 1 0 1 1 1
// 0 0 0 1 0 0 0 1 1 1