#include <bits/stdc++.h>
using namespace std;

int main() {
    int N;
    cin >> N;
    long long dx = 0, dy = 0;
    string s;
    getline(cin, s);
    for (int i = 0; i < N; ++i) {
        getline(cin, s);
        istringstream iss(s);
        string tok;
        while (iss >> tok) {
            int len = tok.length();
            int j = 0;
            while (j < len && isdigit(tok[j])) ++j;
            int k = stoi(tok.substr(0, j));
            char dir = tok[j];
            if (dir == 'N') dy += k;
            else if (dir == 'S') dy -= k;
            else if (dir == 'E') dx += k;
            else if (dir == 'W') dx -= k;
        }
    }
    long long dist2 = dx*dx + dy*dy;
    long long lo = 0, hi = 1;
    while (hi*hi < dist2) hi <<= 1;
    while (lo < hi) {
        long long mid = (lo + hi) / 2;
        if (mid*mid >= dist2) hi = mid;
        else lo = mid + 1;
    }
    cout << lo << endl;
    return 0;
}