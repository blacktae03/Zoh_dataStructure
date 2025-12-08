#include <bits/stdc++.h>
using namespace std;

int N;
queue<int> waitroom[5];
enum Vaccine {
    OLD_MALE = 0,
    OLD_FEMALE,
    CHILD,
    ADULT_FEMALE,
    ADULT_MALE
};

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> N;

    while(N--) {
        Vaccine group;
        int id, age;
        char sex;
        cin >> id >> age >> sex;

        if (age < 16) group = CHILD;
        else if (sex == 'F') group = age < 61 ? ADULT_FEMALE : OLD_FEMALE;
        else if (sex == 'M') group = age < 61 ? ADULT_MALE : OLD_MALE;

        waitroom[group].push(id);
    }

    for (queue<int> Q : waitroom) {
        while (!Q.empty()) {
            cout << Q.front() << '\n';
            Q.pop();
        }
    }
}