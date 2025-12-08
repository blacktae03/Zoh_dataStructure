#include <bits/stdc++.h>
using namespace std;
#define SAMPLE_CYCLE 1440
#define ST get<0>(tmp)
#define EN get<1>(tmp)
#define MN get<2>(tmp)
#define MX get<3>(tmp)
#define MINMAX minmax(mn, mx, pitcoin[*it], pitcoin[*it]);

int N, M, sign;
unordered_map<int, double> pitcoin;
int arr[2000200];
vector<tuple<int, int, double, double>> mnmx;

inline void find_num(const char*& p) {
    sign = -1;
    while (*p && isspace(*p)) ++p;
    if (*p == '-') ++p;
    else sign = 1;
}

inline int fast_atoi(const char*& p) {
    int x = 0;
    find_num(p);
    while (isdigit(*p)) x = x * 10 + (*p++ - '0');
    return x * sign;
}

inline double fast_atof(const char*& p) {
    double res = 0;
    find_num(p);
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

inline void minmax(double & mn, double & mx, double a, double b) {
    mn = min(mn, a);
    mx = max(mx, b);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    FILE* f = fopen("/Users/kimjeongtae/Desktop/Blacktae/Cho_dataStructure/Pitcoin_sample.txt", "rb");
    fseek(f, 0, SEEK_END);
    size_t sz = ftell(f);
    rewind(f);

    char* buf = (char*)malloc(sz + 1);
    fread(buf, 1, sz, f);
    buf[sz] = '\0';
    const char* p = buf;
    N = fast_atoi(p);

    int time, ist, cnt = 0;
    double price, tmn, tmx;

    for (int i = 0; i < N; i++) {
        time = fast_atoi(p);
        price = fast_atof(p);

        if (!cnt) {
            tmn = tmx = price;
            ist = time;
        }
        
        pitcoin[time] = price;
        arr[i] = time;
        minmax(tmn, tmx, price, price);
        cnt++;

        if (cnt == SAMPLE_CYCLE || !N) {
            mnmx.push_back({ist, time, tmn, tmx});
            cnt = 0;
        }
    }



    cin >> M;
    
    int st, en;
    
    while (M--) {
        double mn = 1000000, mx = -1000000;
        cin >> st >> en;

        for (auto tmp : mnmx) {
            if (st <= ST && en > EN) minmax(mn, mx, MN, MX);
            
            else if (st > ST && st <= EN) {
                auto it = lower_bound(arr, arr+N, st+1)-1;
                while (*it <= en && *it <= EN) {
                    MINMAX it++;
                }
            }
            
            else if (en >= ST && en < EN) {
                auto it = lower_bound(arr, arr+N, en+1);
                while (*(--it) >= ST) MINMAX
            }
            
            else if (en < ST) break;
        }

        cout.precision(3);
        cout << fixed << mn << ' ' << mx << '\n';
    }
}
// 443