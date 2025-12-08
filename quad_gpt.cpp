#include <bits/stdc++.h>
using namespace std;

int k;                 // 차원 (2^k)
int n;                 // 실제 크기 = 2^k
string token;          // IMG or QTS
vector<string> image;  // IMG일 때 2차원 데이터 저장

// QTS -> IMG
void decode(const string &s, int &idx, int x, int y, int size, vector<string> &img) {
    if (s[idx] == '0' || s[idx] == '1') {
        // Leaf 노드 → size x size 영역을 모두 같은 값으로 채움
        char val = s[idx++];
        for (int i = x; i < x + size; i++)
            for (int j = y; j < y + size; j++)
                img[i][j] = val;
    } else if (s[idx] == '(') {
        idx++; // '(' 건너뛰기
        int half = size / 2;
        // 순서: 좌상, 우상, 좌하, 우하
        decode(s, idx, x, y, half, img);
        decode(s, idx, x, y + half, half, img);
        decode(s, idx, x + half, y, half, img);
        decode(s, idx, x + half, y + half, half, img);
        idx++; // ')' 건너뛰기
    }
}

// IMG -> QTS
string encode(const vector<string> &img, int x, int y, int size) {
    if (size == 1) return string(1, img[x][y]);

    int half = size / 2;
    string lt = encode(img, x, y, half);
    string rt = encode(img, x, y + half, half);
    string lb = encode(img, x + half, y, half);
    string rb = encode(img, x + half, y + half, half);

    // 네 부분이 모두 같으면 압축
    if (lt.size() == 1 && lt == rt && lt == lb && lt == rb)
        return lt;

    return "(" + lt + rt + lb + rb + ")";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> k >> token;
    n = 1 << k;  // 2^k

    if (token == "IMG") {
        // 이미지 입력
        image.resize(n);
        for (int i = 0; i < n; i++) cin >> image[i];
        cout << encode(image, 0, 0, n) << "\n";
    } else if (token == "QTS") {
        // 쿼드트리 입력
        string qts;
        cin >> qts;
        vector<string> img(n, string(n, '0'));
        int idx = 0;
        decode(qts, idx, 0, 0, n, img);
        for (auto &row : img) cout << row << "\n";
    }

    return 0;
}
