#include <bits/stdc++.h>
using namespace std;
// #define PI 3.14159265358979

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    const double PI = 3.14159265358979;
    double x1, y1, r1, x2, y2, r2;
    cin >> x1 >> y1 >> r1 >> x2 >> y2 >> r2;

    if (r1 < r2) {
        swap(x1, x2);
        swap(y1, y2);
        swap(r1, r2);
    }

    double squareOfHypotenus = ((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1)) * (r1 * r1) / (r1-r2) / (r1-r2);
    double squareOfBase = (squareOfHypotenus - r1) * (squareOfHypotenus - r1) * (r1-r2) * (r1-r2) / r1 / r1;
    double angleOfC1 = acos(r1 / sqrt(squareOfHypotenus));
    
    double lengthOfC1 = r1 * (PI - angleOfC1)* 2;
    double lengthOfC2 = r2 * angleOfC1 * 2;

    double length = sqrt(squareOfBase) * 2 + lengthOfC1 + lengthOfC2;
    double area = (r1+r2) * sqrt(squareOfBase) + r1 * lengthOfC1 / 2 + r2 * lengthOfC2 / 2;
    
    long long lengthAns = length / 1;
    long long areaAns = area / 1;

    cout << areaAns << '\n' << lengthAns;
}
// 두 원의 중심을 지나는 직선과 