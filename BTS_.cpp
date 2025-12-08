#include <bits/stdc++.h>
using namespace std;

string root, node;
unordered_map<string, string> L, R;
int K = -1;

auto hasLeft = [](string cur) {return L.count(cur);};
auto hasRight = [](string cur) {return R.count(cur);};

void nodeWithOneChildOrLeaf(string cur, string par) {
    if (!hasLeft(cur) && !hasRight(cur)) { // leaf
        if (cur > par) R.erase(par);
        else L.erase(par);
    }
    
    else if (hasLeft(cur) && !hasRight(cur)) { // one child with left
        if (cur > par) R[par] = L[cur];
        else L[par] = L[cur];
    }

    else if (hasRight(cur) && !hasLeft(cur)) { // one child with left
        if (cur > par) R[par] = R[cur];
        else L[par] = R[cur];
    }
}

bool BTSFind(string mode) {
    string cur = root;

    while (true) {
        if (mode == "delete") {
            if (cur == node) return true;
            if (!hasLeft(cur) && !hasRight(cur)) return false;
        }
        
        if (node > cur) {
            if (hasRight(cur)) cur = R[cur];
            else if (mode == "insert") {
                R[cur] = node;
                break;
            }
        }
        
        else {
            if (hasLeft(cur)) cur = L[cur];
            else if (mode == "insert") {
                L[cur] = node;
                break;
            }
        }
    }

    return false;
} 

void BTSInsert() {
    cin >> node;

    if (root == "") {
        root = node;
        return;
    }

    BTSFind("insert");
}

void BTSDelete() {
    cin >> node;
    
    string cur = root;
    string par = "";
    
    if (!BTSFind("delete")) return;

    if (!hasLeft(cur) || !hasRight(cur)) nodeWithOneChildOrLeaf(cur, par);
    
    else { // two children
        string exc = cur;
        string exc_par = par;
        
        if (hasLeft(exc)) {
            exc_par = exc;
            exc = L[exc];
            while (hasRight(exc)) {
                exc_par = exc;
                exc = R[exc];
            }
        }
        
        else if (hasRight(exc)) {
            exc_par = exc;
            exc = R[exc];
            while (hasLeft(exc)) {
                exc_par = exc;
                exc = L[exc];
            }
        }
        
        nodeWithOneChildOrLeaf(exc, exc_par);

        if (hasLeft(cur) && L[cur] != exc) {
            L[exc] = L[cur];
            L.erase(cur);
        }

        if (hasRight(cur) && R[cur] != exc) {
            R[exc] = R[cur];
            R.erase(cur);
        }
        
        if (cur != root) { // 지우려는 게 root 아닐 때,
            if (exc > par) R[par] = exc;
            else L[par] = exc;
        }
        
        else root = exc; // 지우려는 게 root 일 때
    }
}

void BTSDFS(string node, int depth) {
    if (hasLeft(node)) BTSDFS(L[node], depth ? depth+1 : 0);
    if (hasRight(node)) BTSDFS(R[node], depth ? depth+1 : 0);
    if ((!depth && (!hasLeft(node) && !hasRight(node))) || depth == K) cout << node << ' ';
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    while (true) {
        string cmd; cin >> cmd;

        if (cmd == "quit") break;
        else if (cmd == "+") BTSInsert();
        else if (cmd == "-") BTSDelete();
        else if (cmd == "depth") { cin >> K; BTSDFS(root, 1); }
        else if (cmd == "leaf") BTSDFS(root, 0);
        else if (cmd == "test") cout << root << ' ' << L[root] << ' ' << L[L[root]];
    }
}