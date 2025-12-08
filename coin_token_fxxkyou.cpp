#include <bits/stdc++.h>
using namespace std;
#define SAMPLE_CYCLE 1500
#define ST first.first
#define EN first.second
#define MN second.first
#define MX second.second // 4

int N, M;
unordered_map<int, double> pitcoin;
vector<int> V;
vector<pair<pair<int, int>, pair<double, double>>> mnmx; // 38

inline int fast_atoi(const char*& p) {
    while (*p && isspace(*p)) ++p;
    int sign = 1, x = 0;
    if (*p == '-') sign = -1, ++p;
    while (isdigit(*p)) x = x * 10 + (*p++ - '0');
    return x * sign;
} // 72

inline double fast_atof(const char*& p) {
    while (*p && isspace(*p)) ++p;
    int sign = 1;
    if (*p == '-') sign = -1, ++p;
    double res = 0.0;
    while (isdigit(*p)) res = res * 10.0 + (*p++ - '0');
    if (*p == '.') {
        ++p;
        double frac = 0.1;
        while (isdigit(*p)) {
            res += (*p++ - '0') * frac;
            frac *= 0.1;
        }
    }
    return res * sign;
} // 115


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    FILE* f = fopen("Pitcoin.txt", "rb");
    fseek(f, 0, SEEK_END);
    size_t sz = ftell(f);
    rewind(f); // 45

    char* buf = (char*)malloc(sz + 1);
    fread(buf, 1, sz, f);
    buf[sz] = '\0';
    fclose(f); // 35

    const char* p = buf;
    N = fast_atoi(p);

    for (int i = 0; i < N; ++i) {
        int time = fast_atoi(p);
        pitcoin[time] = fast_atof(p);
        V.push_back(time);
    }

    free(buf); // 55
    
    double tmn, tmx;
    int st, idx;
    // for (int i = 0; i < N; i++) {
    //     if (i % SAMPLE_CYCLE == 0) st = i;

    //     idx = V[i];
    //     tmn = min(tmn, pitcoin[V[i]]);
    //     tmx = max(tmx, pitcoin[V[i]]);

    //     if ((i+1) % SAMPLE_CYCLE == 0 || i == N-1) {
    //         mnmx.push_back({{V[st], V[i]}, {tmn, tmx}});
    //     }
    // } // 104
    int i = 0;
    for (int t : V) {
        if (i % SAMPLE_CYCLE == 0) st = i;

        tmn = min(tmn, pitcoin[t]);
        tmx = max(tmx, pitcoin[t]);

        if ((i+1) % SAMPLE_CYCLE == 0 || i == N-1) mnmx.push_back({{V[st], V[t]}, {tmn, tmx}});
    } // 104

    cin >> M;
    
    while (M--) {
        int st, en;
        double mn = 1000000, mx = -1000000;
        cin >> st >> en; // 30

        for (auto tmp : mnmx) {
            if (st > tmp.ST && st <= tmp.EN) {
                auto it = lower_bound(V.begin(), V.end(), st+1);
                it--;

                while (*it <= en && *it <= tmp.EN) {
                    mn = min(mn, pitcoin[*it]);
                    mx = max(mx, pitcoin[*it]);
                    it++;
                }
            } // 85

            else if (st <= tmp.ST && en >= tmp.EN) {
                mn = min(mn, tmp.MN);
                mx = max(mx, tmp.MX);
            } // 37

            else if (en >= tmp.ST && en < tmp.EN) {
                auto it = lower_bound(V.begin(), V.end(), en+1);
                
                while (*(--it) >= tmp.ST) {
                    mn = min(mn, pitcoin[*it]);
                    mx = max(mx, pitcoin[*it]);
                }
            }

            else if (en < tmp.ST) break; // 81
        }

        cout.precision(3);
        cout << fixed << mn << ' ' << mx << '\n'; // 18
    }
} // 722