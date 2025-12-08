#include <bits/stdc++.h>
using namespace std;
#define CHANGE change(b);

void change(int & a) {
    a = 5;
    return;
}

bool myOrder(pair<int, vector<int>> a, pair<int, vector<int>> b) {
    return a.second.size() > b.second.size();
}

auto x = [](tuple<int, int, int> a){ return get<0>(a);};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    // // int c = 3;
    // // change(c);
    // // cout << c;

    // // vector<int> V = {1,3,5,7,9};
    // // set<int> S = {1,3,5,7,9};

    // // int a = *lower_bound(V.begin(), V.end(), 6);
    // // int b = *S.lower_bound(6);

    // // cout << a << '\n' << b;

    // // vector<vector<int>> V;
    // // V.push_back({1, 2});
    // // V.push_back({3, 4});
    // // vector<int> t;
    // // t.push_back(0);
    // // t.push_back(1);
    // // cout << t[0];
    // // t.erase(t.begin());
    // // cout << t[0];


    // // for (auto v : V) {
    // //     for (auto num : v) {
    // //         cout << num << ' ';
    // //     }
    // //     cout << '\n';
    // // }

    // // for (auto v : V[0]) {
    // //     cout << v;
    // //     cout << '\n';
    // // }

    // // vector<pair<int, pair<int, int>>> V;
    // // V.push_back({2, {2,3}});
    // // V.push_back({1, {2,3}});
    // // V.push_back({1, {3,3}});

    // // sort(V.begin(), V.end());

    // // for (auto p : V) {
    // //     cout << p.first << ' ' << p.second.first << ' ' << p.second.second << '\n';
    // // }
    // // double s = 3+4+5;
    // // s/=2;
    // // double area = s;
    // // area *= s - 3;
    // // area *= s - 4;
    // // area *= s - 5;
    // // area = sqrt(area);
    // // cout << area << '\n';


    // // for (int i = 0; i < 3; i++) {
    // //     // int c1, c2;
    // //     double asinParam = area * 2;
    // //     asinParam /= 3;
    // //     asinParam /= 4;

    // //     cout << asinParam << '\n';
    // //     // ans += V[i].R * V[i].R * (2*PI-theta[i]) / 2;
    // // }

    // // int a;
    // // double b;
    // // cin >> a >> b;

    // // cout << a << ' ' << b << '\n';

    // // int a[5] = {1,10,100,1000,10000};
    // // int b = 3;
    // // CHANGE
    // // int * p = a;
    // // cout << *p++ << '\n';
    // // cout << *p << '\n';
    // // cout << b << '\n';

    // // auto it = lower_bound(a, a+5, 10);
    // // it++;
    // // cout << *it;

    // // unordered_map<string, int> M;

    // // M["KIM"] = 1;
    // // M["KIM"]++;

    // vector<pair<int, int>> V;

    // V.push_back({1,4});
    // V.push_back({4,1});

    // sort(V.begin(), V.end(), [](pair<int, int> a, pair<int, int> b) {
    //     return a > b; // 내림차순
    // });

    // // sort(V.begin(), V.end(), greater<>()); // 내림차순

    // // for (auto p : V) cout << p.first << ' ' << p.second << '\n';

    // map<int, int> M;
    // M[0] = 1;
    // M[1] = 2;
    // M[2] = 3;
    // // cout << M.size();

    // // cout << accumulate(M.begin(), M.end(), 0); 에러

    // vector<map<int, int>> VM(10);

    // VM[0][0] = 1;
    // VM[0][1] = 2;

    // VM[0].erase(1);

    // // for (auto [k, v] : VM[0]) cout << k << ' ' << v << '\n';

    // // set<pair<int, int>, greater<>> S;
    // // S.insert({1,2});
    // // S.insert({2,0});
    // // S.insert({1,1});
    // // S.erase({1,2});

    // // for (auto [k, v] : S) cout << k << ' ' << v << '\n';

    // // stack<int> S;
    // // S.push(1);
    // // S.push(2);
    // // S.push(3);
    // // int sz = 5;
    // // sz = min(sz, (int)S.size());
    // // pair<int, int> tmp = {S.size(), 3040};
    // // cout << tmp.first << ' ' << tmp.second << '\n';
    // // cout << sz << '\n';


    // // tuple<int, int, int> tp = {1, 2, 3};
    // // tuple<int, int, int> tp2 = {1, 3, 2};
    // // tuple<int, int, int> ans = max(tp, tp2);
    // // cout << get<0>(ans) << ' ' << get<1>(ans) << ' ' << get<2>(ans) << ' ';

    // unordered_map<string, vector<string>> func;
    // string name, str;
    // cin >> name;
    // func[name] = {};
    
    // do {
    //     cin >> str;
    //     func[name].push_back(str);
    // } while (str != "$");

    // for (auto oput : func[name]) cout << oput << ' ';
    // cout << '\n';

    // string tmp = "M-K";
    // if (tmp[2] == 'K') cout << "COMPARISON POSSIBLE\n";

    // // string tmp2 = "M";
    // // if (tmp2 == "" + 'M') cout << "CHAR TO STRING POSSIBLE\n";
    // string tmp3 = "";
    // char tmp4 = 'M';
    // tmp3 += tmp4;
    // tmp3 += '-';
    // cout << tmp3 + "abcd";
    // cout << '\n';
    


    // int arr[3] = {2,2,3};
    // cout << min_element(arr, arr+3) - arr;

    // cout << "\nLIST TEST\n";

    // list<int> L = {1,2,3,4,5};

    // for (auto it = L.begin(); it != L.end(); *it += 3, it++) {
    //     if (*it == 2) {
    //         auto nxt = it;
    //         nxt++;
    //         L.erase(nxt);
    //     }
    //     cout << *it << ' ';
    // }
    // // for (auto it = L.begin(); it != L.end(); it++) {
    // //     cout << *it << ' ';
    // //     // if (*it == 2) L.erase(it);
    // // }

    // for (int n : L) cout << n << ' ';

    // int a = 0;

    // if (a == 1) cout << a; cout << a;

    
    // auto it = L.begin();
    // it--;
    // if (it == L.end()) cout << "BEGIN - 1 == END!!!!\n";


    // L.push_back(6);

    // for (int n : L) cout << n << ' ';
    // cout << '\n';

    // vector<int> V = {1,2,3,2,3,4};

    // V.erase(remove(V.begin(), V.end(), 2), V.end());

    // for (auto num : V) cout << num << ' ';

    unordered_map<string, vector<string>> adj;

    adj["abcd"].push_back("cdef");
    adj["abcd"].push_back("cdef");
    adj["abcd"].push_back("cdef");

    for (auto [k, v] : adj) {
        cout << v.size() << '\n';

        for (auto val : v) cout << val << ' ';
    }
    int tmp = '@';
    cout << tmp;

    int a;
    int b = 3;

    if ((a = b+1) == 5) cout << "\nO\n";
    cout << a << '\n';

    // string str = "";

    // if (!str) cout << "skrr"; // error

    pair<int, int[4]> p;

    p.second[3] = 3;
    p.second[0] = 0;
    p.second[1] = 1;
    p.second[2] = 2;

    p.first = 100;

    cout << p.first << ' ' << p.second[0] << ' ' << p.second[1] << ' ' << p.second[2] << ' ' << p.second[3];
    cout << '\n';

    int i[5] = {5,4,3,-2,0};
    for (int n : i) {
        if (n) cout << n << ' ';
    }
}