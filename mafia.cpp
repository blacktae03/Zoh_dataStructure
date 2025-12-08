#include <bits/stdc++.h>
using namespace std;

int N, juniors;
pair<int, string> root = {INT_MIN, ""};
unordered_map<string, vector<string>> children;
unordered_map<string, int> juniorCount, depthCount;
unordered_set<string> members;

struct cmp {
    bool operator()(tuple<int, int, string> a, tuple<int, int, string> b) const {
        int aJunior, aDepth; string aName; tie(aJunior, aDepth, aName) = a;
        int bJunior, bDepth; string bName; tie(bJunior, bDepth, bName) = b;

        if (aJunior != bJunior) return aJunior > bJunior;
        if (aDepth != bDepth) return aDepth < bDepth;
        return aName < bName;
    };
};
set<tuple<int, int, string>, cmp> ranking;

void BFS(string name, bool juniorOrDepth) {
    if (juniorOrDepth) depthCount[name] = 0;
    else juniors = 0;
    
    queue<string> Q;
    Q.push(name);
    
    while(!Q.empty()) {
        string cur = Q.front();
        Q.pop();
        
        for (auto child : children[cur]) {
            Q.push(child);
            if (juniorOrDepth) depthCount[child] = depthCount[cur] + 1;
            else juniors++;
        }
    }
}

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;

    for (int i = 0; i < N-1; i++) {
        string person, boss;
        cin >> person >> boss;

        children[boss].push_back(person);

        members.insert(boss);
        members.insert(person);
    }
    
    for (auto name : members) {
        juniors = 0;
        BFS(name, false);
        juniorCount[name] = juniors;
        root = max(root, {juniors, name});
    }

    BFS(root.second, true);

    for (auto name : members) ranking.insert({juniorCount[name], depthCount[name], name});

    for (auto [dummy1, dummy2, name] : ranking) cout << name << '\n';
}