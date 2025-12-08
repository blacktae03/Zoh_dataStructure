// del recursion
// 남은 과업 : insert, del, find, dfs
#include <bits/stdc++.h>
using namespace std;

string root, node, cur;
unordered_map<string, string> L, R, par;
int K = -1;
vector<string> found;

auto currentHasLeft = [](){return L.count(cur);};
auto currentHasRight = [](){return R.count(cur);};

// void inorder(string node) {
//     if (L.count(node)) inorder(L[node]);
//     cout << node << ' ';
//     if (R.count(node)) inorder(R[node]);
// }

// void nodeWithOneChildOrLeaf(string cur, string par) {
//     if (L.count(cur)) { // one child with left
//         if (cur > par) R[par] = L[cur];
//         else L[par] = L[cur];
//     }
    
//     else if (R.count(cur)) { // one child with right
//         if (cur > par) R[par] = R[cur];
//         else L[par] = R[cur];
//     }
    
//     else { // leaf
//         if (cur > par) R.erase(par);
//         else L.erase(par);
//     }
// }

void BTSInsert() {
    cin >> node;
    
    if (root == "") root = node;
    else {
        cur = root;

        while (true) {
            if (node == cur) return;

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

        par[node] = cur;
    }
}

bool BTSFind(string node) {
    cur = root;
    string par = "";

    while(true) {
        if (node == cur) return true;
        par = cur;

        if (node > cur && currentHasRight()) cur = R[cur];
        else if (node < cur && currentHasLeft()) cur = L[cur];
        else return false;
    }
}

void BTSDelete(string node) {
    if (!L.count(node) && !R.count(node)) { // base condition
        if (node == root) root = "";
        else {
            if (node > par[node]) R.erase(par[node]);
            else L.erase(par[node]);
            par.erase(node);
        }
        return;
    }
    
    string start = node; // 삭제할 값 start에 옮김.

    if (L.count(node)) {
        node = L[node];
        while (R.count(node)) node = R[node];
        // node에는 start를 덮어씌울 값이 저장됨.
        BTSDelete(node);
    }

    else if (R.count(node)) {
        node = R[node];
        while (L.count(node)) node = L[node];
        BTSDelete(node);
    }

    if (L.count(start)) {
        L[node] = L[start];
        par[L[node]] = node;
    }
    if (R.count(start)) {
        R[node] = R[start];
        par[R[node]] = node;
    }
    if (par.count(start)) {
        par[node] = par[start];
        if (node > par[node]) R[par[node]] = node;
        else L[par[node]] = node;
    }
    else root = node;
}
// 자식이 없으면 삭제한다.
// 왼쪽에 자식이 있으면 왼쪽 subtree의 최댓값을 찾아서 삭제할 값을 그 값으로 덮어 씌운다.
// 왼쪽에 없고 오른쪽에 자식이 있으면 오른쪽 subtree의 최솟값을 찾아서 삭제할 값을 그 값으로 덮어 씌운다.

void BTSDFS(string node, int depth) {
    if ((!depth && !L.count(node) && !R.count(node)) || (depth && depth == K)) found.push_back(node);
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
        if (cmd == "-") {
            cin >> node;
            if (BTSFind(node)) BTSDelete(node);
        }        
        else { // depth or leaf
            bool isDepth = cmd == "depth";
            if (isDepth) cin >> K;
            BTSDFS(root, (int)isDepth);
            if (found.empty()) cout << "NO";
            for (auto str : found) cout << str << ' ';
            cout << '\n';
            found.clear();
        }
        // if (cmd == "inorder") inorder(root);
        // if (cmd == "root") cout << root << '\n';
    }
}