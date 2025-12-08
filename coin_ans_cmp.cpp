#include <bits/stdc++.h>
// #include <sys/mman.h>
// #include <sys/stat.h>
// #include <fcntl.h>
// #include <unistd.h>
using namespace std;
#define SAMPLE_CYCLE 1440
#define ST get<0>(tmp)
#define EN get<1>(tmp)
#define MN get<2>(tmp)
#define MX get<3>(tmp)
#define MINMAX minmax(mn, mx, pitcoin[*it], pitcoin[*it]);
#define INTERVAL i % SAMPLE_CYCLE == 0

int N, M, sign;
unordered_map<int, double> pitcoin;
int arr[2000200];
vector<tuple<int, int, double, double>> mnmx;
// char *fend, *p;
char *buf, *p;
string ans[10010];

inline void find_num() {
    sign = -1;
    while (*p && isspace(*p)) ++p;
    if (*p == '-') ++p;
    else sign = 1;
}

inline int fast_atoi() {
    int x = 0;
    find_num();
    while (isdigit(*p)) x = x * 10 + (*p++ - '0');
    return x * sign;
}

inline double fast_atof() {
    double res = 0.0;
    find_num();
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

    // int fd = open("/Users/kimjeongtae/Desktop/Blacktae/Cho_dataStructure/Pitcoin_sample.txt", O_RDONLY);
    // struct stat sb;
    // size_t sz = sb.st_size;

    // p = (char*)mmap(nullptr, sz, PROT_READ, MAP_PRIVATE, fd, 0);
    // fend = p + sz;

    FILE* f = fopen("/Users/kimjeongtae/Desktop/Blacktae/Cho_dataStructure/Pitcoin_sample.txt", "rb");
    fseek(f, 0, SEEK_END);
    size_t sz = ftell(f);
    rewind(f);

    buf = (char*)malloc(sz + 1);
    fread(buf, 1, sz, f);
    buf[sz] = '\0';
    p = buf;

    N = fast_atoi();

    int i = 0, ist;
    double tmn, tmx;

    while (i < N) {
        int x = fast_atoi();
        double y = fast_atof();

        if (INTERVAL) tmn = tmx = y, ist = x;
        
        pitcoin[x] = y;
        arr[i++] = x;
        minmax(tmn, tmx, y, y);

        if (INTERVAL || i == N-1) mnmx.push_back({ist, x, tmn, tmx});
    }

    // munmap((void*)p, sz);
    // close(fd);

    cin >> M;
    
    int st, en;
    int j = 0;

    ofstream outFile("1out.txt");
    while (M--) {
        double mn = 1000000, mx = -1000000;
        cin >> st >> en;

        for (auto tmp : mnmx) {
            if (st <= ST && en > EN) minmax(mn, mx, MN, MX);
            
            else if (st > ST && st <= EN) {
                auto it = lower_bound(arr, arr+N, st+1)-1;
                while (*it <= en && *it <= EN) {MINMAX it++;}
            }
            
            else if (en >= ST && en < EN) {
                auto it = lower_bound(arr, arr+N, en+1);
                while (*(--it) >= ST) MINMAX
            }
            
            else if (en < ST) break;
        }

        cout.precision(3);
        cout << fixed << mn << ' ' << mx << '\n';

        string tmp = format("{:.3f} {:.3f}\n", mn, mx);

    }
}
