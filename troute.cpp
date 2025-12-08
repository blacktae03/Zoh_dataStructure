#include <bits/stdc++.h>
using namespace std;

int N;
int leftDist, rightDist;
unordered_map<char, char> L, R, par;
vector<char> startRoute, endRoute, inorder;

void inorder_traverse(char root) {
    if (L.count(root)) inorder_traverse(L[root]);
    inorder.push_back(root);
    if (R.count(root)) inorder_traverse(R[root]);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;

    while (N--) {
        char node, left, right;
        cin >> node >> left >> right;

        if (left != '-') {
            L[node] = left;
            par[left] = node;
        }
        if (right != '-') {
            R[node] = right;
            par[right] = node;
        }
    }

    char st, en, downStart;
    cin >> st >> en;
    char rst = st, ren = en;
    while (true) {
        startRoute.push_back(st);
        if(!par.count(st)) break;
        st = par[st];
    }

    while (true) {
        endRoute.push_back(en);
        if (find(startRoute.begin(), startRoute.end(), en) != startRoute.end()) {
            downStart = en;
            break;
        }
        if (!par.count(en)) break;
        en = par[en];
    }

    rightDist = endRoute.size()-1;
    leftDist = find(startRoute.begin(), startRoute.end(), downStart) - startRoute.begin();

    inorder_traverse(*(startRoute.end()-1));

    auto it_st = find(inorder.begin(), inorder.end(), rst);
    auto it_en = find(inorder.begin(), inorder.end(), ren);
    
    if (distance(inorder.begin(), it_st) > distance(inorder.begin(), it_en)) swap(leftDist, rightDist);

    // for (auto c : startRoute) cout << c << ' ';
    // cout << '\n';
    // for (auto c : endRoute) cout << c << ' ';
    // cout << '\n';

    cout << leftDist << ' ' << rightDist;
}