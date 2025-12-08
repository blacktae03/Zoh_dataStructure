#include <bits/stdc++.h>
using namespace std;

struct Node {
    string key;
    Node *L, *R;
    Node(string k) : key(k), L(nullptr), R(nullptr) {}
};

Node* root = nullptr;
vector<string> found;
int K;

void BTSInsert(string k) {
    if (!root) {
        root = new Node(k);
        return;
    }

    Node *n = root, *p = nullptr;

    while (n) {
        p = n;
        if (k == n->key) return;
        n = (k < n->key ? n->L : n->R);
    }

    if (k < p->key) p->L = new Node(k);
    else p->R = new Node(k);
}

Node* BTSFind(Node* n, string k) {
    if (!n) return nullptr;
    if (n->key == k) return n;
    return BTSFind(k < n->key ? n->L : n->R, k);
}

Node* BTSFindMax(Node* n) {
    while (n->R) n = n->R;
    return n;
}

Node* BTSFindMin(Node* n) {
    while (n->L) n = n->L;
    return n;
}

Node* BTSDelete(Node* n, string k) {
    if (!n) return nullptr;

    if (k < n->key) {
        n->L = BTSDelete(n->L, k);
        return n;
    }
    else if (k > n->key) {
        n->R = BTSDelete(n->R, k);
        return n;
    }

    if (!n->L && !n->R) {
        delete n;
        return nullptr;
    }

    if (n->L) {
        Node* p = BTSFindMax(n->L);
        n->key = p->key;
        n->L = BTSDelete(n->L, p->key);
        return n;
    }

    Node* s = BTSFindMin(n->R);
    n->key = s->key;
    n->R = BTSDelete(n->R, s->key);
    return n;
}

void BTSDfs(Node* n, int depth) {
    if (!n) return;

    if (depth == 0) {
        if (!n->L && !n->R) found.push_back(n->key);
        else {
            BTSDfs(n->L, 0);
            BTSDfs(n->R, 0);
        }
        return;
    }

    if (depth == K) {
        found.push_back(n->key);
        return;
    }

    BTSDfs(n->L, depth + 1);
    BTSDfs(n->R, depth + 1);
}

int main() {
    while (true) {
        string cmd;
        cin >> cmd;

        if (cmd == "quit") break;

        if (cmd == "+") {
            string x;
            cin >> x;
            BTSInsert(x);
        }
        else if (cmd == "-") {
            string x;
            cin >> x;
            if (BTSFind(root, x)) root = BTSDelete(root, x);
        }
        else if (cmd == "depth") {
            cin >> K;
            found.clear();
            BTSDfs(root, 1);

            if (found.empty()) cout << "NO\n";
            else {
                for (auto s : found) cout << s << " ";
                cout << "\n";
            }
        }
        else if (cmd == "leaf") {
            found.clear();
            BTSDfs(root, 0);

            for (auto s : found) cout << s << " ";
            cout << "\n";
        }
    }
}
