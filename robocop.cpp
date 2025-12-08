#include <bits/stdc++.h>
// c++의 웬만한 헤더파일이 다 포함되어 있는 헤더파일. 코딩테스트 때는 유용하지만 조환규 교수님께서 실무 때는 쓰지 말라고 하셨습니다.
using namespace std;
#define X first
#define Y second
// 다각형의 각 점의 좌표를 pair 변수에 저장할 예정이므로, 가독성을 높이기 위해 #define 매크로를 사용하였습니다.

int K, timeNeededToFinish; // K는 다각형 점의 개수, timeNeededToFinish는 한 바퀴 도는 데에 소모되는 시간을 기록하는 변수. 전역 변수이므로 따로 초기화하지 않아도 0으로 초기화 됨.
int dx[4] = {-1,0,1,0}; // 0 : 왼쪽, 1 : 위, 2 : 오른쪽, 3 : 아래
int dy[4] = {0,1,0,-1};
pair<int, int> start; // 다각형의 첫번째 점.
enum Direction // dx, dy의 인덱스에 매칭하기 위한 enum class
{
    LEFT = 0,
    UP, // = 1
    RIGHT, // = 2
    DOWN // = 3
};
vector<pair<Direction, int>> V; // 점과 점 사이의 거리 및 방향을 기록할 벡터.

int makePolygon(pair<int, int> & current, pair<int, int> & before) { // makePolygon 함수가 dist 값을 반환하기 전, before에 current 값을 복사하여 재활용하기 위해 매개변수를 참조형 변수로 설정.
    int dist; // 두 점 사이의 거리를 기록할 변수
    
    if (current.X == before.X) { // X 좌표가 같으므로 위 또는 아래로 이동할 예정
        dist = abs(current.Y - before.Y); // 거리는 Y값의 차로 확정
        if (current.Y > before.Y) V.push_back({UP, dist}); // 현재 Y 좌표가 전의 Y 좌표보다 크므로 방향은 위로 확정.
        else V.push_back({DOWN, dist}); // 위가 아니면 아래.
    }
    
    else { // X 좌표가 다르면 Y 좌표는 같다는 뜻이고, 방향은 왼쪽 또는 오른쪽으로 이동할 예정
        dist = abs(current.X - before.X); // 거리는 X값의 차로 확정.
        if (current.X > before.X) V.push_back({RIGHT, dist}); // 현재 X 좌표가 전의 X 좌표보다 크므로 방향은 오른쪽으로 확정.
        else V.push_back({LEFT, dist}); // 오른쪽이 아니면 왼쪽.
    }   
    
    before = current; // before에 current 값을 복사해서 다음 makePolygon 함수가 호출되면 재활용 가능.
    
    return dist;
} // 이전에 입력된 다각형의 점과 현재 입력된 다각형의 점의 좌표를 비교하여 V 벡터에 방향을 표현하는 값과 두 점 사이의 거리를 넣는 함수

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    
    cin >> K;
    
    cin >> start.X >> start.Y;
    pair<int, int> before = start;

    while(--K) {
        // 이렇게 while문의 조건을 선언하면, K-1번 반복함. K번 반복하게 하고 싶으면 while(K--) 사용하면 됨. while문이 끝나면 K의 값이 0 또는 -1(K--일 경우)로 변하므로 K를 K 변수를 다시 쓸 일이 없을 때만 활용 가능.
        pair<int, int> current;
        cin >> current.X >> current.Y;
        timeNeededToFinish += makePolygon(current, before); // makePolygon에서 반환되는 값(거리)을 timeNeededToFinish에 더해주면 모든 좌표가 주어졌을 때는 한바퀴 도는 데 필요한 시간이 저장 될 것임.
    } // 다각형의 좌표를 입력 받아서 이전의 다각형 좌표와의 거리 및 방향을 기록하는 반복문.

    timeNeededToFinish += makePolygon(start, before);
    // 마지막 점과 시작 점 사이의 거리와 방향을 기록하고, 거리를 timeNeededToFinish 변수에 더함.
    
    for (int i = 0; i < 5; i++) { // 5번 반복
        int timePassed;
        cin >> timePassed;
        pair<int, int> location = start;
        timePassed %= timeNeededToFinish;
        // 한 바퀴 도는 데에 걸리는 시간으로 나눈 나머지로 시간을 계산하여 불필요한 연산을 줄일 예정.
        
        for (auto p : V) {
            if (timePassed <= 0) break; // 남은 시간이 다 없어질 떄까지 이동.
            location.X += min(p.second, timePassed) * dx[p.first]; // 남은 시간과 p.second(점 사이 거리) 중 작은 값 만큼 이동. 남은 시간보다 더 이동하면 안되기 때문.
            location.Y += min(p.second, timePassed) * dy[p.first]; // p.first는 점 사이를 이동하는 방향.
            // dx, dy의 인덱스와 방향 enum 값을 일치시켰기 때문에 위 두 줄 처럼 짜면 해당 방향으로 이동할 수 있음.
            timePassed -= p.second; // 시간 차감.
        } // 점을 따라 이동하는 과정을 표현한 반복문

        cout << location.X << ' ' << location.Y << '\n'; // 최종 이동 위치 출력
    }

    return 0;
}