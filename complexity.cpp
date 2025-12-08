#include <bits/stdc++.h>
using namespace std;

string parsed = "";
int ans;
stack<int> deg;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    string code;
    deg.push(0);
    
    while(getline(cin, code)) {
        for (char c : code) {
            if (c != '{' && c != '}') continue;
    
            if (c == '{') deg.push(deg.top()+1);
            else {
                ans += deg.top();
                deg.pop();
            }
        }   
    }
    
    cout << ans;
}