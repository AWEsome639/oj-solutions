#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string S;
    int Q;
    if (!(cin >> N)) return 0;
    cin >> S >> Q;
    vector<int> lastAssign(N, -1);
    vector<char> assignChar(N, 0);
    int lastConvIdx = -1, lastConvType = 0;
    for (int i = 0; i < Q; ++i) {
        int t, x;
        char c;
        cin >> t >> x >> c;
        if (t == 1) {
            lastAssign[x - 1] = i;
            assignChar[x - 1] = c;
        } else {
            lastConvIdx = i;
            lastConvType = t;
        }
    }
    for (int i = 0; i < N; ++i) {
        if (lastAssign[i] > lastConvIdx) {
            // Assignment happens after the last global conversion: keep its case.
            S[i] = assignChar[i];
        } else {
            char ch = (lastAssign[i] != -1) ? assignChar[i] : S[i];
            if (lastConvType == 2)
                ch = (char)tolower((unsigned char)ch);
            else if (lastConvType == 3)
                ch = (char)toupper((unsigned char)ch);
            S[i] = ch;
        }
    }
    cout << S << '\n';
    return 0;
}
