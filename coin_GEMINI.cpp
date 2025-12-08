
#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <iomanip>

using namespace std;

const double INF = 1e18;

// Node for segment tree
struct Node {
    double min_val;
    double max_val;
};

// Time and price data
vector<int> times;
vector<double> prices;
vector<Node> tree;

// Fast I/O
void fast_io() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cout.tie(NULL);
}

// Build segment tree
void build(int node, int start, int end) {
    if (start == end) {
        tree[node] = {prices[start], prices[start]};
        return;
    }
    int mid = (start + end) / 2;
    build(2 * node, start, mid);
    build(2 * node + 1, mid + 1, end);
    tree[node].min_val = min(tree[2 * node].min_val, tree[2 * node + 1].min_val);
    tree[node].max_val = max(tree[2 * node].max_val, tree[2 * node + 1].max_val);
}

// Query segment tree
Node query(int node, int start, int end, int l, int r) {
    if (r < start || end < l || l > r) {
        return {INF, -INF};
    }
    if (l <= start && end <= r) {
        return tree[node];
    }
    int mid = (start + end) / 2;
    Node p1 = query(2 * node, start, mid, l, r);
    Node p2 = query(2 * node + 1, mid + 1, end, l, r);
    return {min(p1.min_val, p2.min_val), max(p1.max_val, p2.max_val)};
}

int main() {
    fast_io();

    // Open Pitcoin.txt
    ifstream pitcoin_file("Pitcoin.txt");
    if (!pitcoin_file.is_open()) {
        cerr << "Error opening Pitcoin.txt" << endl;
        return 1;
    }

    int n;
    pitcoin_file >> n;

    times.resize(n);
    prices.resize(n);

    for (int i = 0; i < n; ++i) {
        pitcoin_file >> times[i] >> prices[i];
    }
    pitcoin_file.close();

    // Build segment tree
    tree.resize(4 * n);
    build(1, 0, n - 1);

    int m;
    cin >> m;

    cout << fixed << setprecision(3);

    for (int i = 0; i < m; ++i) {
        int t1, t2;
        cin >> t1 >> t2;

        // Find indices using binary search (upper_bound)
        auto it1 = upper_bound(times.begin(), times.end(), t1);
        int idx1 = distance(times.begin(), it1) -1;
        if (it1 != times.begin() && *(it1-1) == t1) {
             idx1 = distance(times.begin(), it1) -1;
        } else {
             if (it1 == times.begin()) idx1 = 0;
             else idx1 = distance(times.begin(), it1) -1;
        }


        auto it2 = upper_bound(times.begin(), times.end(), t2);
        int idx2 = distance(times.begin(), it2) - 1;
         if (it2 == times.begin()){
            //This case should not happen based on problem description t1 < t2
            //but as a safe guard
            idx2 = 0;
        }


        if (idx1 < 0) idx1 = 0;
        if (idx2 < 0) idx2 = 0;


        Node result = query(1, 0, n - 1, idx1, idx2);

        cout << result.min_val << " " << result.max_val << endl;
    }

    return 0;
}
