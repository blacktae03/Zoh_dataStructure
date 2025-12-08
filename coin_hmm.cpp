#include <bits/stdc++.h>
using namespace std;
#define SAMPLE_CYCLE 1500
#define ST first.first
#define EN first.second
#define MN second.first
#define MX second.second

int N, M;
unordered_map<int, double> pitcoin;
vector<int> V;
vector<pair<pair<int, int>, pair<double, double>>> mnmx;


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    FILE* file = fopen("Pitcoin.txt", "r");

    fscanf(file, "%d", &N);

    int i, cnt = 0, ist;
    double d, tmn, tmx;
    while (fscanf(file, "%d %lf", &i, &d) == 2) {
        if (!cnt) {
            tmn = d;
            tmx = d;
            ist = i;
        }
        pitcoin[i] = d;
        V.push_back(i);
        tmn = min(tmn, d);
        tmx = max(tmx, d);
        cnt++;

        if (cnt == SAMPLE_CYCLE) {
            mnmx.push_back({{ist, i}, {tmn, tmx}});
            cnt = 0;
        }
    }

    fclose(file);

    // int idx = 0;
    // for (int i = 0; i < N; i++) {
    //     if (i % SAMPLE_CYCLE == 0) {
    //         mnmx.push_back({{V[i], 0}, {0.0, 0.0}});
    //         tmn = pitcoin[V[i]];
    //         tmx = pitcoin[V[i]];
    //     }

    //     tmn = min(tmn, pitcoin[V[i]]);
    //     tmx = max(tmx, pitcoin[V[i]]);

    //     if ((i+1) % SAMPLE_CYCLE == 0 || i == N-1) {
    //         mnmx[idx].EN = V[i];
    //         mnmx[idx].MN = tmn;
    //         mnmx[idx].MX = tmx;
    //         idx++;
    //     }
    // }

    cin >> M;
    
    int st, en;
    
    while (M--) {
        double mn = 1000000, mx = -1000000;
        cin >> st >> en;

        for (auto tmp : mnmx) {
            if (st > tmp.ST && st <= tmp.EN) {
                auto it = lower_bound(V.begin(), V.end(), st+1);
                it--;

                while (*it <= en && *it <= tmp.EN) {
                    mn = min(mn, pitcoin[*it]);
                    mx = max(mx, pitcoin[*it]);
                    it++;
                }
            }

            else if (st <= tmp.ST && en >= tmp.EN) {
                mn = min(mn, tmp.MN);
                mx = max(mx, tmp.MX);
            }

            else if (en >= tmp.ST && en < tmp.EN) {
                auto it = lower_bound(V.begin(), V.end(), en+1);
                
                while (*(--it) >= tmp.ST) {
                    mn = min(mn, pitcoin[*it]);
                    mx = max(mx, pitcoin[*it]);
                }
            }

            else if (en < tmp.ST) break;
        }

        cout.precision(3);
        cout << fixed << mn << ' ' << mx << '\n';
    }
}