#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    string MTxt1, MTxt2;
    getline(cin, MTxt1);
    getline(cin, MTxt2);

    string buffer;
    stringstream ss1(MTxt1);
    stringstream ss2(MTxt2);

    set<string> set1, set2;

    while(getline(ss1, buffer, ' ')) set1.insert(buffer);
    while(getline(ss2, buffer, ' ')) set2.insert(buffer);

    for (string word : set1) cout << word << ' ';
    cout << '\n';
    for (string word : set2) cout << word << ' ';
    cout << '\n';

    set<string> unionSet, xorSet, intersectionSet, differenceSet;

    //
}