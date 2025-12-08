#include <bits/stdc++.h>
using namespace std;

// 빠르게 정수 파싱
inline int fast_atoi(const char*& p) {
    int x = 0;
    while (*p && isspace(*p)) ++p; // 공백 건너뛰기
    bool neg = false;
    if (*p == '-') {
        neg = true;
        ++p;
    }
    while (*p && isdigit(*p)) {
        x = x * 10 + (*p - '0');
        ++p;
    }
    return neg ? -x : x;
}

// 빠르게 실수 파싱 (간단한 버전)
inline double fast_atof(const char*& p) {
    while (*p && isspace(*p)) ++p; // 공백 건너뛰기
    bool neg = false;
    if (*p == '-') {
        neg = true;
        ++p;
    }

    double result = 0.0;
    while (*p && isdigit(*p)) {
        result = result * 10.0 + (*p - '0');
        ++p;
    }

    if (*p == '.') {
        ++p;
        double frac = 0.0;
        double base = 0.1;
        while (*p && isdigit(*p)) {
            frac += (*p - '0') * base;
            base *= 0.1;
            ++p;
        }
        result += frac;
    }

    return neg ? -result : result;
}

int main() {
    FILE* file = fopen("/Users/kimjeongtae/Desktop/Blacktae/Cho_dataStructure/sample-3/Pitcoin.txt", "rb");
    if (!file) {
        perror("파일 열기 실패");
        return 1;
    }

    // 파일 크기 얻기
    fseek(file, 0, SEEK_END);
    size_t filesize = ftell(file);
    rewind(file);

    // 전체 파일을 메모리에 읽기
    char* buffer = (char*)malloc(filesize + 1);
    fread(buffer, 1, filesize, file);
    buffer[filesize] = '\0'; // 널 종료
    fclose(file);

    const char* ptr = buffer;

    // 첫 줄: 데이터 개수
    int n = fast_atoi(ptr);
    std::vector<pair<int, double>> data;
    data.reserve(n);

    for (int i = 0; i < n; ++i) {
        int a = fast_atoi(ptr);
        double b = fast_atof(ptr);
        data.push_back({a, b});
    }

    free(buffer); // 메모리 해제

    // 확인용 출력 (앞 5개)
    for (int i = 0; i < 5 && i < data.size(); ++i) {
        printf("%d %.6f\n", data[i].first, data[i].second);
    }

    return 0;
}
