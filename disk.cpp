// testcase 1개 0점, 간소화.
#include <bits/stdc++.h>
using namespace std;
#define NAME (*it).first
#define SIZE (*it).second

int V;
vector<string> files;
list<pair<string, int>> disk;

void diskWrite() {
    string fileName; int fileSize;
    bool found = false;
    cin >> fileName >> fileSize;
    
    if (find(files.begin(), files.end(), fileName) != files.end()) {
        found = true;
        cout << "error\n";
        return;
    }
    
    if (V < fileSize) {
        cout << "diskfull\n";
        return;
    }
    
    for (auto it = disk.begin(); it != disk.end(); it++) {
        if (NAME != "" || SIZE < fileSize) continue;

        if (fileSize == SIZE) NAME = fileName;
        else {
            disk.insert(it, {fileName, fileSize});
            SIZE -= fileSize;
        }
        V -= fileSize;
        files.push_back(fileName);
        return;
    }
    
    for (auto it = disk.begin(); it != disk.end(); it++) {
        if (NAME != "") continue;
        
        int occupied = min(fileSize, SIZE);
        
        disk.insert(it, {fileName, occupied});
        SIZE -= occupied;
        fileSize -= occupied;
        V -= occupied;
        
        if (!SIZE) {
            it = disk.erase(it);
            it--;
        }

        if (!fileSize) break;
    }

    files.push_back(fileName);
}

void diskDelete() {
    string fileName;
    bool found = false;
    cin >> fileName;

    for (auto it = disk.begin(); it != disk.end(); it++) {
        if (NAME != fileName) continue;
        found = true;
        NAME = "";
        // disk.insert(it, {"", SIZE});
        V += SIZE;
        auto nxt = it, prev = it;
        nxt++; prev--;

        if (nxt != disk.end() && (*nxt).first == "") {
            SIZE += (*nxt).second;
            disk.erase(nxt);
        }

        if (prev != disk.end() && (*prev).first == "") {
            SIZE += (*prev).second;
            disk.erase(prev);
        }
    }

    if (!found) cout << "error\n";
    else files.erase(remove(files.begin(), files.end(), fileName), files.end());
}

void diskShow() {
    string fileName; cin >> fileName;
    bool found = false;
    int dist = 0;

    for (auto it = disk.begin(); it != disk.end(); it++) {
        // if (NAME != fileName) continue;
        if (NAME == fileName) {
            found = true;
            cout << dist << ' ';
        }
        dist += SIZE;
    }

    if (!found) cout << "error";
    cout << '\n';
}

void diskCompact() {
    for (auto it = disk.begin(); it != disk.end(); it++) {
        if (NAME != "") continue;
        it = disk.erase(it);
        it--;
    }

    for (auto it = disk.begin(); it != disk.end(); it++) {
        auto nxt = it;
        nxt++;
        if (nxt == disk.end() || NAME != (*nxt).first) continue;

        SIZE += (*nxt).second;
        disk.erase(nxt);
        it--;
    }

    disk.push_back({"", V});
}

// void diskCondition() {
//     for (auto [fileName, fileSize] : disk) cout << fileName << ' ' << fileSize << " | ";
//     cout << "V = " << V << '\n';
// }

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);

    cin >> V;
    disk.push_back({"", V});

    while (true) {
        string cmd; cin >> cmd;
        if (cmd == "end") break;

        if (cmd == "write") diskWrite();
        else if (cmd == "delete") diskDelete();
        else if (cmd == "show") diskShow();
        else if (cmd == "compact") diskCompact();

        // diskCondition();
    }
}