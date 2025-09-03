#include <bits/stdc++.h>
using namespace std;

void change(int & a) {
    a = 5;
    return;
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    int c = 3;
    change(c);
    cout << c;
}