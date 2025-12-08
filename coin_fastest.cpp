#include <bits/stdc++.h>
using namespace std;
#define SAMPLE_CYCLE 1500
#define ST get<0>(tmp)
#define EN get<1>(tmp)
#define MN get<2>(tmp)
#define MX get<3>(tmp)

int N, M;
unordered_map<int, double> pitcoin;
vector<int> V;
vector<tuple<int, int, double, double>> mnmx;

inline int fast_atoi(const char*& p) {
    while (*p && isspace(*p)) ++p;
    int sign = 1, x = 0;
    if (*p == '-') sign = -1, ++p;
    while (isdigit(*p)) x = x * 10 + (*p++ - '0');
    return x * sign;
}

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
}


int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    FILE* f = fopen("Pitcoin.txt", "rb");
    fseek(f, 0, SEEK_END);
    size_t sz = ftell(f);
    rewind(f);

    char* buf = (char*)malloc(sz + 1);
    fread(buf, 1, sz, f);
    buf[sz] = '\0';
    fclose(f);

    const char* p = buf;
    N = fast_atoi(p);

    int time, ist, cnt = 0;
    double price, tmn, tmx;

    for (int i = 0; i < N; ++i) {
        time = fast_atoi(p);
        price = fast_atof(p);

        if (!cnt) {
            tmn = price;
            tmx = price;
            ist = time;
        }
        
        pitcoin[time] = price;
        V.push_back(time);
        tmn = min(tmn, price);
        tmx = max(tmx, price);
        cnt++;

        if (cnt == SAMPLE_CYCLE) {
            mnmx.push_back({ist, time, tmn, tmx});
            cnt = 0;
        }
    }

    free(buf);

    cin >> M;
    
    int st, en;
    
    while (M--) {
        double mn = 1000000, mx = -1000000;
        cin >> st >> en;

        for (auto tmp : mnmx) {
            if (st <= ST && en > EN) {
                mn = min(mn, MN);
                mx = max(mx, MX);
            }

            else if (st > ST && st <= EN) {
                auto it = lower_bound(V.begin(), V.end(), st+1)-1;

                while (*it <= en && *it <= EN) {
                    mn = min(mn, pitcoin[*it]);
                    mx = max(mx, pitcoin[*(it++)]);
                }
            }

            else if (en >= ST && en < EN) {
                auto it = lower_bound(V.begin(), V.end(), en+1);
                
                while (*(--it) >= ST) {
                    mn = min(mn, pitcoin[*it]);
                    mx = max(mx, pitcoin[*it]);
                }
            }

            else if (en < ST) break;
        }

        cout.precision(3);
        cout << fixed << mn << ' ' << mx << '\n';
    }
}