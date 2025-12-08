#include <bits/stdc++.h>
using namespace std;

string root = "";
unordered_map<string, string> L, R;

void BTSInsert() {
    string node;
    cin >> node;

    if (root == "") root = node;
    else {
        string cur = root;

        while (true) {
            if (node > cur) {
                if (R.count(cur)) cur = R[cur];
                else {
                    R[cur] = node;
                    break;
                }
            }

            else {
                if (L.count(cur)) cur = L[cur];
                else {
                    L[cur] = node;
                    break;
                }
            }
        }
    }

    // cout << node << " INSERT COMPLETED!\n";
}

void BTSDelete() {
    string node;
    cin >> node;
    
    string cur = root;
    string par = "";
    
    while (true) {
        if (cur == node) break;
        par = cur;
        
        if (node > cur && R.count(cur)) cur = R[cur];
        else if (node < cur && L.count(cur)) cur = L[cur];
        else return;
    }

    string exc = cur;
    string exc_par = par;
    
    while (L.count(exc) || R.count(exc)) {
        // exc_par = exc;

        if (L.count(exc)) {
            exc_par = exc;
            exc = L[exc];
            while (R.count(exc)) {
                exc_par = exc;
                exc = R[exc];
            }
        }

        else if (R.count(exc)) {
            exc_par = exc;
            exc = R[exc];
            while (L.count(exc)) {
                exc_par = exc;
                exc = L[exc];
            }
        }
    }

    if (L.count(cur) && L[cur] != exc) {
        L[exc] = L[cur];
        L.erase(cur);
    }

    if (R.count(cur) && R[cur] != exc) {
        R[exc] = R[cur];
        R.erase(cur);
    }
    
    if (exc != cur) { // 지우려는 게 leaf 노드 아닐 때만 아래 수행.
        if (cur != root) { // 지우려는 게 root 아닐 때,
            if (exc > par) R[par] = exc;
            else L[par] = exc;
        }
        
        else root = exc; // 지우려는 게 root 일 때
    }
    // exc를 cur 자리로 옮기는 작업
    
    // exc는 무조건 leaf
    if (exc_par == "") root = ""; // exc가 알고보니 root일 때,
    else {
        if (exc > exc_par) R.erase(exc_par);
        else L.erase(exc_par);
    }
    // exc 자리를 비우는 작업
    // cout << cur << " " << par << " " << exc << " " << exc_par << '\n';

    // cout << node << " DELETE COMPLETED!\n";
}

void BTSBFS() {
    int depth; cin >> depth;
    unordered_map<string, int> dist; dist[root] = 1;
    queue<string> Q; Q.push(root);
    set<string> ans;

    if (depth == 1) {
        cout << root << '\n';
        return;
    }

    while(!Q.empty()) {
        string cur = Q.front(); Q.pop();
        string left, right;

        if (L.count(cur)) {
            left = L[cur]; 
            if ((dist[left] = dist[cur] + 1) < depth) Q.push(left);
            else ans.insert(left);
        }
        if (R.count(cur)) {
            right = R[cur];
            if ((dist[right] = dist[cur] + 1) < depth) Q.push(right);
            else ans.insert(right);
        }
    }
    // cout << "DEPTH " << depth << " COMPLETED!\n";
    if (ans.empty()) cout << "NO";
    else for (auto str : ans) cout << str << ' ';
    cout << '\n';
}

void BTSDFS(string node) {
    // cout << node << ' ';
    if (L.count(node)) BTSDFS(L[node]);
    if (R.count(node)) BTSDFS(R[node]);
    if (!L.count(node) && !R.count(node)) cout << node << ' ';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    while (true) {
        string cmd; cin >> cmd;

        if (cmd == "quit") break;
        else if (cmd == "+") BTSInsert();
        else if (cmd == "-") BTSDelete();
        else if (cmd == "depth") BTSBFS();
        else if (cmd == "leaf") { BTSDFS(root); cout << '\n'; }
        else if (cmd == "test") cout << "chip " << L["chip"] << " " << R["chip"] << " " << R["machine"] << ' ' << L["machine"] << '\n'; 
    }
}