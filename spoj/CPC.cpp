#include <bits/stdc++.h>
using namespace std;

bool isOld(const string& s) {
    if (s.size() != 7) return false;
    for (int i = 0; i < 3; ++i) {
        if (!(s[i] >= 'A' && s[i] <= 'Z')) return false;
    }
    for (int i = 3; i < 7; ++i) {
        if (!(s[i] >= '0' && s[i] <= '9')) return false;
    }
    return true;
}

bool isNew(const string& s) {
    if (s.size() != 7) return false;
    const string allowed = "BDEFGHJKLNOQRSTUVWXYZ";
    for (int i = 0; i < 5; ++i) {
        if (allowed.find(s[i]) == string::npos) return false;
    }
    for (int i = 5; i < 7; ++i) {
        if (!(s[i] >= '0' && s[i] <= '9')) return false;
    }
    return true;
}

long long rankOld(const string& s) {
    long long v = 0;
    for (int i = 0; i < 3; ++i) {
        v = v * 26 + (s[i] - 'A');
    }
    v = v * 10000 + stoi(s.substr(3, 4));
    return v;
}

long long rankNew(const string& s) {
    const string allowed = "BDEFGHJKLNOQRSTUVWXYZ";
    long long v = 0;
    for (int i = 0; i < 5; ++i) {
        v = v * 21 + (allowed.find(s[i]));
    }
    v = v * 100 + stoi(s.substr(5, 2));
    return 175760000LL + v;
}

long long getRank(const string& s) {
    if (isOld(s)) return rankOld(s);
    if (isNew(s)) return rankNew(s);
    return -1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string SM, SI;
    long long C;
    while (cin >> SM >> SI >> C) {
        if (SM == "*" && SI == "*" && C == 0) break;
        long long rM = getRank(SM);
        long long rI = getRank(SI);
        if (rM < 0 || rI < 0) {
            cout << "N\n";
            continue;
        }
        if (rI > rM && rI <= rM + C) {
            cout << "Y\n";
        } else {
            cout << "N\n";
        }
    }
    return 0;
}
