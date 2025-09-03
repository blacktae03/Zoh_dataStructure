#include <bits/stdc++.h>
using namespace std;

int numOfPart;
map<int, string> priceAndName;
unordered_set<int> NONEList;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> numOfPart;

    while (numOfPart--) {
        string name;
        int price;
        cin >> name >> price;

        if (priceAndName.find(price) != priceAndName.end()) NONEList.insert(price);
        priceAndName[price] = name;
    }

    for (auto n : NONEList) priceAndName.erase(n);

    if (priceAndName.empty()) cout << "NONE";
    else cout << prev(priceAndName.end())->second;
}