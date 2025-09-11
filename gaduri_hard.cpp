#include <bits/stdc++.h>
using namespace std;
#define R first
#define X second.first
#define Y second.second

vector<pair<double, pair<double, double>>> V;
vector<pair<int, int>> order = {{1, 2}, {0, 2}, {0, 1}};
vector<double> theta = {0, 0, 0};
double dist[3][3];
const double PI = 3.14159265358979;
double ans = 0;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int c1, c2;
    
    for (int i = 0; i < 3; i++) {
        double r, x, y;
        cin >> x >> y >> r;
        V.push_back({r, {x, y}});
    }
    
    sort (V.begin(), V.end());
    // for (auto p : V) {
    //     cout << p.R << ' ' << p.X << ' ' << p.Y << '\n';
    // }
    
    double s = 0;
    
    for (auto p : order) {
        // int c1, c2;
        bool same = 0;
        tie(c1, c2) = p;
        double r1, r2, x1, x2, y1, y2;
        tie (r1, r2, x1, x2, y1, y2) = {V[c1].R, V[c2].R, V[c1].X, V[c2].X, V[c1].Y, V[c2].Y};
        if (r1 == r2) same = 1;

        double dist12pow = (y1 - y2) * (y1 - y2) + (x1 - x2) * (x1 - x2);
        dist[c1][c2] = sqrt(dist12pow);
        double base12 = same ? dist[c1][c2] : sqrt(dist12pow - (r1 - r2) * (r1 - r2));
        ans += base12 * (r1 + r2) / 2;
        // cout << "dist" << p.first << p.second << "pow : " << dist12pow << '\n'; // 24704, 25012, 34900
        // cout << "base" << p.first << p.second << " : " << base12 << '\n'; // 157.17188044, 157.94935897, 186.68422536
        
        theta[c1] += atan((r2-r1) / base12) + PI/2;
        theta[c2] += same ? PI/2 : atan(base12 / (r2-r1));
        // cout << "theta" << c1 << " : " << atan((r2-r1) / base12) << '\n'; // 157.17188044, 157.94935897, 186.68422536
        // cout << "theta" << c2 << " : " << atan(base12 / (r2-r1)) << '\n'; // 1.56443395, 1.52019043, 1.53331741
        s += dist[c1][c2];
    }

    s /= 2;
    double triArea = s;
    // for (int i = 0; i < 3; i++) {
    //     for (int j = 0; j < 3; j++) {
    //         cout << dist[i][j] << ' ';
    //     }
    //     cout << '\n';
    // }

    for (auto p : order) {
        // int c1, c2;
        tie(c1, c2) = p;
        triArea *= s - dist[c1][c2];
    }

    triArea = sqrt(triArea);
    ans += triArea;

    // cout << triArea << '\n';

    for (int i = 0; i < 3; i++) {
        // int c1, c2;
        double asinParam = triArea * 2;
        int i1, i2;
        tie (i1, i2) = order[i];

        tie (c1, c2) = order[i1];
        asinParam /= dist[c1][c2];
        tie (c1, c2) = order[i2];
        asinParam /= dist[c1][c2];

        theta[i] += asin(asinParam);
        
        // cout << "asinParam" << i << " : " << asinParam << '\n'; // 1.56443395, 1.52019043, 1.53331741
        // cout << "theta" << i << " : " << asin(asinParam) << '\n'; // 1.56443395, 1.52019043, 1.53331741
        ans += V[i].R * V[i].R * (2*PI-theta[i]) / 2;
    }

    // for (int i = 0; i < 3; i++) cout << "theta" << i << " : " << theta[i] << '\n';
    // for (int i = 0; i < 3; i++) 

    cout << floor(ans);
}
// 0909 : 가두리의 직선이 3개인 경우는 완료.
// 2개인 경우와 4개인 경우 판별 및 구현해야함.