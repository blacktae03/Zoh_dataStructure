#include <bits/stdc++.h>
using namespace std;

string root, node, cur;
unordered_map<string, string> L, R;
int K = -1;
bool depth_found;

auto currentHasLeft = [](){return L.count(cur);};
auto currentHasRight = [](){return R.count(cur);};

// void inorder(string node) {
//     if (L.count(node)) inorder(L[node]);
//     cout << node << ' ';
//     if (R.count(node)) inorder(R[node]);
// }

void nodeWithOneChildOrLeaf(string cur, string par) {
    if (L.count(cur)) { // one child with left
        if (cur > par) R[par] = L[cur];
        else L[par] = L[cur];
    }
    
    else if (R.count(cur)) { // one child with right
        if (cur > par) R[par] = R[cur];
        else L[par] = R[cur];
    }
    
    else { // leaf
        if (cur > par) R.erase(par);
        else L.erase(par);
    }
}

void BTSInsert() {
    cin >> node;

    if (root == "") root = node;
    else {
        cur = root;

        while (true) {
            if (node == cur) break;

            if (node > cur) {
                if (currentHasRight()) cur = R[cur];
                else {
                    R[cur] = node;
                    break;
                }
            }

            else {
                if (currentHasLeft()) cur = L[cur];
                else {
                    L[cur] = node;
                    break;
                }
            }
        }
    }
}

void BTSDelete() {
    cin >> node;
    
    cur = root;
    string par = "";
    
    while (true) {
        if (cur == node) break;
        par = cur;
        
        if (node > cur && currentHasRight()) cur = R[cur];
        else if (node < cur && currentHasLeft()) cur = L[cur];
        else return;
    } // find
    // 이제 cur은 삭제할 노드의 이름.

    if (!currentHasLeft() || !currentHasRight()) nodeWithOneChildOrLeaf(cur, par);
    
    else { // two children
        string exc = cur; // 후속노드 찾기
        string exc_par = par;
        
        // if (L.count(exc)) {
        exc_par = exc;
        exc = L[exc];
        while (R.count(exc)) {
            exc_par = exc;
            exc = R[exc];
        }
        // } // 이제 exc == 후속노드. (이름 복사 된 상태)
        
        nodeWithOneChildOrLeaf(exc, exc_par); // 후속노드를 삭제
        // 이제 원래 삭제하려던 자리에 후속노드를 넣어야함.

        if (currentHasLeft()) {
            L[exc] = L[cur];
            L.erase(cur);
        } // exc의 왼쪽 자식을 cur의 왼쪽 자식으로 바꾸기.

        if (currentHasRight()) {
            R[exc] = R[cur];
            R.erase(cur);
        } // exc의 오른쪽 자식을 cur의 오른쪽 자식으로 바꾸기.
        
        if (cur != root) { // 지우려는 게 root 아닐 때,
            if (exc > par) R[par] = exc;
            else L[par] = exc;
        } // exc의 부모를 cur의 부모로 바꾸기.
        
        else root = exc; // 지우려는 게 root 일 때
        // 부모가 없으면 root를 바꾸기.
    }
}

void BTSDFS(string node, int depth) {
    if ((!depth && !L.count(node) && !R.count(node)) || depth == K) {
        depth_found = true;
        cout << node << ' ';
    }
    else {
        if (L.count(node)) BTSDFS(L[node], depth ? depth+1 : 0);
        if (R.count(node)) BTSDFS(R[node], depth ? depth+1 : 0);
    }
}

int main() {
    // ios::sync_with_stdio(0);
    // cin.tie(0);

    while (true) {
        string cmd; cin >> cmd;

        if (cmd == "quit") break;
        if (cmd == "+") BTSInsert();
        if (cmd == "-") BTSDelete();
        if (cmd == "depth") {
            cin >> K;
            depth_found = false;
            BTSDFS(root, 1);
            cout << (depth_found ? "" : "NO") << '\n';
        }
        if (cmd == "leaf") {
            BTSDFS(root, 0);
            cout << '\n';
        }
        // if (cmd == "inorder") inorder(root);
        // if (cmd == "root") cout << root << '\n';
    }
}