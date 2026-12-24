#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll dp[51][51][51][51];
static int nxtA[51][26], nxtB[51][26], nxtC[51][26], nxtD[51][26];
static void buildNext(const string &s, int nxt[51][26]) {
    int n = (int)s.size();
    for (int c = 0; c < 26; ++c) nxt[n][c] = -1;
    for (int i = n - 1; i >= 0; --i) {
        for (int c = 0; c < 26; ++c) nxt[i][c] = nxt[i + 1][c];
        nxt[i][s[i] - 'a'] = i;
    }
}
int main() {
    string A, B, C, D;
    if (!getline(cin, A)) return 0;
    getline(cin, B); getline(cin, C); getline(cin, D);
    while (!A.empty() && (A.back() == '\r' || A.back() == ' ')) A.pop_back();
    while (!B.empty() && (B.back() == '\r' || B.back() == ' ')) B.pop_back();
    while (!C.empty() && (C.back() == '\r' || C.back() == ' ')) C.pop_back();
    while (!D.empty() && (D.back() == '\r' || D.back() == ' ')) D.pop_back();
    int n1 = (int)A.size(), n2 = (int)B.size(), n3 = (int)C.size(), n4 = (int)D.size();
    buildNext(A, nxtA); buildNext(B, nxtB); buildNext(C, nxtC); buildNext(D, nxtD);
    for (int i = n1; i >= 0; --i) {
        for (int j = n2; j >= 0; --j) {
            for (int k = n3; k >= 0; --k) {
                for (int l = n4; l >= 0; --l) {
                    if (i == n1 || j == n2 || k == n3 || l == n4) { dp[i][j][k][l] = 0; continue; }
                    ll total = 0;
                    for (int c = 0; c < 26; ++c) {
                        int pa = nxtA[i][c];
                        if (pa < 0) continue;
                        int pb = nxtB[j][c];
                        if (pb < 0) continue;
                        int pc = nxtC[k][c];
                        if (pc < 0) continue;
                        int pd = nxtD[l][c];
                        if (pd < 0) continue;
                        total += 1 + dp[pa + 1][pb + 1][pc + 1][pd + 1];
                    }
                    dp[i][j][k][l] = total;
                }
            }
        }
    }
    printf("%lld\n", dp[0][0][0][0]);
    return 0;
}
