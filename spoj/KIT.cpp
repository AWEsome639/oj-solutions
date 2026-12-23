#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<int> pad(N);
    for (int i = 0; i < N; ++i) cin >> pad[i];
    string word;
    int pos = 0;
    while (cin >> word) {
        if (word == "-1") break;
        string out;
        out.reserve(word.size());
        for (char c : word) {
            int shift = (pos < N ? pad[pos] : 0);
            if (pos < N) ++pos;
            out.push_back(char('a' + (c - 'a' + shift) % 26));
        }
        cout << out << '\n';
    }
    return 0;
}
