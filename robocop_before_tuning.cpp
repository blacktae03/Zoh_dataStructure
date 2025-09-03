// 잘 돌아가지만 코드를 좀 더 이쁘게 만들 예정.
#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second

int N, timeNeededToFinish;
int dx[4] = {-1,0,1,0};
int dy[4] = {0,1,0,-1};
pair<int, int> start;
enum Direction
{
    LEFT = 0,
    UP,
    RIGHT,
    DOWN
};
vector<pair<Direction, int>> V;



int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    cin >> N;
    
    cin >> start.X >> start.Y;
    pair<int, int> before = start;

    while(--N) {
        int x1, y1;
        cin >> x1 >> y1;

        // 함수로 묶자
        int dist;
        
        if (x1 == before.X) {
            dist = abs(y1-before.Y);
            if (y1 > before.Y) V.push_back({UP, dist});
            else V.push_back({DOWN, dist});
        }
        
        else {
            dist = abs(x1-before.X);
            if (x1 > before.X) V.push_back({RIGHT, x1-before.X});
            else V.push_back({LEFT, before.X-x1});
        }
        
        timeNeededToFinish += dist; // return dist;
        // 여기까지
        before = {x1, y1};
    }
    
    int dist;
    
    if (start.X == before.X) {
        dist = abs(start.Y-before.Y);
        if (start.Y > before.Y) V.push_back({UP, dist});
        else V.push_back({DOWN, dist});
    }
    
    else {
        dist = abs(start.X-before.X);
        if (start.X > before.X) V.push_back({RIGHT, dist});
        else V.push_back({LEFT, dist});
    }

    timeNeededToFinish += dist;
    
    for (int i = 0; i < 5; i++) {
        int timePassed;
        cin >> timePassed;
        pair<int, int> location = start;
        timePassed %= timeNeededToFinish;
        
        for (auto p : V) {
            if (timePassed <= 0) break;
            location.X += min(p.second, timePassed) * dx[p.first];
            location.Y += min(p.second, timePassed) * dy[p.first];
            timePassed -= p.second;
        }

        cout << location.X << ' ' << location.Y << '\n';
    }

    return 0;
}