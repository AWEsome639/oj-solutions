#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    if (!(cin >> N >> S)) return 0;
    string best = S;
    int L = -1;
    for (int i = 0; i < N; i++) if (S[i] == 'p') { L = i; break; }
    if (L >= 0) {
        for (int R = L; R < N; R++) {
            string t = S;
            for (int k = L; k <= R; k++) {
                char c = S[L + R - k];
                t[k] = (c == 'd') ? 'p' : 'd';
            }
            if (t < best) best = t;
        }
    }
    cout << best << "\n";
    return 0;
}
