#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    int st = -1; vector<int> bars;
    for (int i = 0; i < N; ++i) {
        if (S[i] == '*') st = i;
        if (S[i] == '|') bars.push_back(i);
    }
    bool in = (bars.size() == 2 && bars[0] < st && st < bars[1]);
    cout << (in ? "in" : "out") << "\n";
    return 0;
}
