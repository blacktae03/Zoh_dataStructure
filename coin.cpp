#include <bits/stdc++.h>
using namespace std;
#define SELF_BUILD_MAX_TREE1 buildMaxTree(prices, maxTree, 2 * node, st, mid);
#define SELF_BUILD_MAX_TREE2 buildMaxTree(prices, maxTree, 2 * node + 1, mid + 1, en);
#define SELF_BUILD_MIN_TREE1 buildMinTree(prices, minTree, 2 * node, st, mid);
#define SELF_BUILD_MIN_TREE2 buildMinTree(prices, minTree, 2 * node + 1, mid + 1, en);
#define SELF_SEARCH_QUERY_MAX1 queryMax(maxTree, 2 * node, st, mid, L, R);
#define SELF_SEARCH_QUERY_MAX2 queryMax(maxTree, 2 * node + 1, mid + 1, en, L, R);
#define SELF_SEARCH_QUERY_MIN1 queryMin(minTree, 2 * node, st, mid, L, R);
#define SELF_SEARCH_QUERY_MIN2 queryMin(minTree, 2 * node + 1, mid + 1, en, L, R);

int N, M;
vector<double> leaves, minTree(10000000), maxTree(10000000);
vector<int> V;

void buildMaxTree(vector<double>& prices, vector<double>& maxTree, int node, int st, int en) {
    if (st == en) {
        maxTree[node] = prices[st];
        return;
    }
    int mid = (st + en) / 2;
    SELF_BUILD_MAX_TREE1
    SELF_BUILD_MAX_TREE2
    maxTree[node] = max(maxTree[2 * node], maxTree[2 * node + 1]);
}

void buildMinTree(vector<double>& prices, vector<double>& minTree, int node, int st, int en) {
    if (st == en) {
        minTree[node] = prices[st];
        return;
    }
    int mid = (st + en) / 2;
    SELF_BUILD_MIN_TREE1
    SELF_BUILD_MIN_TREE2
    minTree[node] = min(minTree[2 * node], minTree[2 * node + 1]);
}

double queryMax(vector<double>& maxTree, int node, int st, int en, int L, int R) {
    if (R < st || en < L) return -10000000.0;
    if (L <= st && en <= R) return maxTree[node];
    int mid = (st + en) / 2;
    double p1 = SELF_SEARCH_QUERY_MAX1
    double p2 = SELF_SEARCH_QUERY_MAX2
    return max(p1, p2);
}

double queryMin(vector<double>& minTree, int node, int st, int en, int L, int R) {
    if (R < st || en < L) return 10000000.0;
    if (L <= st && en <= R) return minTree[node];
    int mid = (st + en) / 2;
    double p1 = SELF_SEARCH_QUERY_MIN1
    double p2 = SELF_SEARCH_QUERY_MIN2
    return min(p1, p2);
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    ifstream pitcoin("Pitcoin.txt");
    pitcoin >> N;

    for (int i = 0; i < N; i++) {
        int x;
        double y;
        pitcoin >> x >> y;
        
        V.push_back(x);
        leaves.push_back(y);
    }

    buildMinTree(leaves, minTree, 1, 0, N-1);
    buildMaxTree(leaves, maxTree, 1, 0, N-1);
    
    cin >> M;
    int timeBegin, timeEnd;

    while (M--) {
        cin >> timeBegin >> timeEnd;
        int idxBegin = lower_bound(V.begin(), V.end(), timeBegin+1) - V.begin() - 1;
        int idxEnd = lower_bound(V.begin(), V.end(), timeEnd+1) - V.begin() - 1;
        
        double mn = queryMin(minTree, 1, 0, N-1, idxBegin, idxEnd);
        double mx = queryMax(maxTree, 1, 0, N-1, idxBegin, idxEnd);

        cout.precision(3);
        cout << fixed << mn << ' ' << mx << '\n';
    }
}