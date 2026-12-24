#include <bits/stdc++.h>
using namespace std;
static bool similar(char a, char b) {
    if (a == b) return true;
    if ((a == '1' && b == 'l') || (a == 'l' && b == '1')) return true;
    if ((a == '0' && b == 'o') || (a == 'o' && b == '0')) return true;
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S, T;
    if (!(cin >> N >> S >> T)) return 0;
    for (int i = 0; i < N; ++i) if (!similar(S[i], T[i])) { cout << "No\n"; return 0; }
    cout << "Yes\n";
    return 0;
}
