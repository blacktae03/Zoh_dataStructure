#include <bits/stdc++.h>
using namespace std;
#define X first
#define Y second

int K, timeNeededToFinish, timeFirstMeet;
int dx[4] = {-1,0,1,0};
int dy[4] = {0,1,0,-1};
pair<int, int> start1, start2;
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
    
    cin >> start1.X >> start1.Y;
    pair<int, int> before = start1;

    for (int i = 2; i <= K; i++) {
        pair<int, int> current;
        cin >> current.X >> current.Y;
        timeNeededToFinish += makePolygon(current, before);
        if (i == K/2) {
            start2 = current;
            timeFirstMeet = timeNeededToFinish / 2 + 1; // (timeNeededToFinish+1) / 2
        }
    }

    timeNeededToFinish += makePolygon(start1, before);
    
    int timePassed;
    cin >> timePassed;
    pair<int, int> location1 = start1, location2 = start2;
    timePassed %= timeNeededToFinish;
    int timePassedBackup = timePassed;
    
    for (auto p : V) {
        if (timePassed <= 0) break;
        location1.X += min(p.second, timePassed) * dx[p.first];
        location1.Y += min(p.second, timePassed) * dy[p.first];
        timePassed -= p.second;
    }
    
    reverse(V.begin(), V.end());
    rotate(V.begin(), V.end()-K/2+1, V.end());
    timePassed = timePassedBackup;

    for (auto p : V) {
        if (timePassed <= 0) break;
        location2.X += min(p.second, timePassed) * dx[(p.first+2)%4];
        location2.Y += min(p.second, timePassed) * dy[(p.first+2)%4];
        timePassed -= p.second;
    }

    if (timePassedBackup >= timeFirstMeet && timePassedBackup < timeFirstMeet + timeNeededToFinish / 2) swap(location1, location2);

    cout << location1.X << ' ' << location1.Y << '\n' << location2.X << ' ' << location2.Y;

    return 0;
}