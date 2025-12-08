#include <bits/stdc++.h>
using namespace std;

int K, sz;
string kind, str, brd[130];
int QTSidx;

string IMG2QTS(int x, int y, int sz) {
    if (sz == 1) return string(1, brd[x][y]);

    int half = sz / 2;
    string qd1 = IMG2QTS(x, y + half, half);
    string qd2 = IMG2QTS(x, y, half);
    string qd3 = IMG2QTS(x + half, y, half);
    string qd4 = IMG2QTS(x + half, y + half, half);

    if (qd1.size() == 1 && qd1 == qd2 && qd1 == qd3 && qd1 == qd4) return qd1;

    return "(" + qd1 + qd2 + qd3 + qd4 + ")";
}

void QTS2IMG(int x, int y, int sz) {
    if (str[QTSidx] == '0' || str[QTSidx] == '1') {
        char val = str[QTSidx++];
        for (int i = x; i < x + sz; i++)
            for (int j = y; j < y + sz; j++)
                brd[i][j] = val;
    }
    
    else if (str[QTSidx] == '(') {
        QTSidx++; // skip '('
        int half = sz / 2;
        QTS2IMG(x, y + half, half); // qd1
        QTS2IMG(x, y, half); // qd2
        QTS2IMG(x + half, y, half); // qd3
        QTS2IMG(x + half, y + half, half); // qd4
        QTSidx++; // skip ')'
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> K >> kind;
    sz = 1 << K;

    if (kind == "QTS") {
        cin >> str;
        for (int i = 0; i < sz; i++) {
            for (int j = 0; j < sz; j++) {
                brd[i].push_back('0');
            }
        }
        QTS2IMG(0, 0, sz);

        for (int i = 0; i < sz; i++) cout << brd[i] << "\n";
    }

    else {
        for (int i = 0; i < sz; i++) cin >> brd[i];
        cout << IMG2QTS(0, 0, sz);
    }


}