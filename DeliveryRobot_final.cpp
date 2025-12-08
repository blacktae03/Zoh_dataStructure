#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second
// 왜 86이지 미치겟네

int N, K;
bool brd[30][30];
array<int, 4> dist[30][30];
int dx[4] = {-1,0,1,0}, dy[4] = {0,1,0,-1}; // up right down left

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
   
    cin >> N >> K;
    
    array<int, 4> init = {INT_MAX, INT_MAX, INT_MAX, INT_MAX};
    for (int i = 0; i < N; i++) for (int j = 0; j < N; j++) cin >> brd[i][j];
    for (int i = 0; i < N; i++) fill(dist[i], dist[i]+30, init);
   
    queue<pair<int, int>> Q;
    pair<int, int> start = {N-1, 0};
    Q.push(start);
    dist[start.X][start.Y] = {0, 0, 0, 0};

    while (!Q.empty()) {
        pair<int, int> cur = Q.front(); Q.pop();
        array<int, 4> curdist = dist[cur.X][cur.Y]; // 지금 칸에 내가 어떤 방향으로 도착했을 때, 이만큼 걸렸다를 표시함.
        // fill(curdist, curdist+4, dist[cur.X][cur.Y].first + 1);
        // for (int i = 0; i < 4; i++) curdist[i] += dist[cur.X][cur.Y].second[i] ? 0 : K;
       
        for (int dir = 0; dir < 4; dir++) {
            int nx = cur.X + dx[dir];
            int ny = cur.Y + dy[dir];
            int ndist = curdist[dir] == INT_MAX ? *min_element(curdist.begin(), curdist.end()) + 1 + K : curdist[dir] + 1; 
           
            if (nx < 0 || nx >= N || ny < 0 || ny >= N || brd[nx][ny]) continue; // out of bound or wall
            if (ndist >= dist[nx][ny][dir]) continue; // >= or > ? dist[nx][ny].first != -1 && 

            dist[nx][ny][dir] = ndist; // 시간 더 작으면 초기화 dist[nx][ny].first == -1 ||
            // 내가 지금 방향으로 도달했을 때 계산한 시간이 작거나 같으면 내 방향 true로 바꾸기
            Q.push({nx, ny});
        }
    }

    // for (int i = 0; i < N; i++) {
    //     for (int j = 0; j < N; j++) {
    //         cout << '|';
    //         for (int num : dist[i][j]) cout << (num == INT_MAX ? -1 : num) << ' ';
    //         cout << "| ";
    //     }
    //     cout << '\n';
    // }

    int ans = *min_element(dist[0][N-1].begin(), dist[0][N-1].end());
    if (ans == INT_MAX) ans = -1;
    cout << ans;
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


// // [0][N-3]에서 만났는데
// 한 놈은 왼쪽에서 오른쪽을 가면서 왔고
// 한 놈은 아래에서 위로 가면서 왔어.
// 근데 
// 왼->오 : 18 만큼 걸렸고 dir == 1
// 아래 -> 위 : 17 만큼 걸린 거야. dir == 0
// 그때 Q에 0, N-3이 들어갔을 때, 0, N-3에서
// dir = 0 -> 벽
// dir = 1 -> dist[0][N-3][1], 18 + 1. -> 한 번 더 이동 -> 20으로 마무리.
// 원래 내 방법이면 17 + 1 + K + 1 -> 19+K로 마무리.
// dir = 2 -> dist[0][N-3][2], INIT -> 17 + 1 + K이용
// dir = 3 -> dist[0][N-3][3], INIT -> 17 + 1 + K이용
// 굳이 큐에 방향 정보가 필ㅇ할까?