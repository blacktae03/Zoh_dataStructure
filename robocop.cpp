#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second

int K, timeNeededToFinish;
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

int makePolygon(pair<int, int> & current, pair<int, int> & before) {
    int dist;
    
    if (current.X == before.X) {
        dist = abs(current.Y - before.Y);
        if (current.Y > before.Y) V.push_back({UP, dist});
        else V.push_back({DOWN, dist});
    }
    
    else {
        dist = abs(current.X - before.X);
        if (current.X > before.X) V.push_back({RIGHT, dist});
        else V.push_back({LEFT, dist});
    }   
    
    before = current;

    return dist;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    cin >> K;
    
    cin >> start.X >> start.Y;
    pair<int, int> before = start;

    while(--K) {
        pair<int, int> current;
        cin >> current.X >> current.Y;
        timeNeededToFinish += makePolygon(current, before);
    }

    timeNeededToFinish += makePolygon(start, before);
    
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