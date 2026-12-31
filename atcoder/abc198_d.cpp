#include <bits/stdc++.h>
using namespace std;
// ABC198 D - Send More Money
// Alphametic S1 + S2 = S3 with distinct digits per letter, no leading zeros.
// Brute force over the at most 10 distinct letters, assigning digits in
// increasing order so the lexicographically smallest solution is printed first.
string S[3];
int idOf[26];
vector<int> ord;              // letter ids in order of appearance
int digitOf[26];
bool used[10];
long long val[3];
int L;

static bool build() {
    long long sum = 0;
    for (int i = 0; i < 3; i++) {
        long long v = 0;
        for (size_t j = 0; j < S[i].size(); j++) {
            v = v * 10 + digitOf[S[i][j] - 'a'];
        }
        val[i] = v;
        sum += (i < 2 ? v : 0);
        if (i < 2 && S[i].size() > 1 && digitOf[S[i][0] - 'a'] == 0) return false;
    }
    if (S[2].size() > 1 && digitOf[S[2][0] - 'a'] == 0) return false;
    // N_i must be positive integers, so no value may collapse to 0.
    if (val[0] == 0 || val[1] == 0 || val[2] == 0) return false;
    return val[0] + val[1] == val[2];
}

static bool dfs(int k) {
    if (k == L) return build();
    int c = ord[k];
    for (int d = 0; d <= 9; d++) {
        if (used[d]) continue;
        used[d] = true;
        digitOf[c] = d;
        if (dfs(k + 1)) return true;
        used[d] = false;
    }
    return false;
}

int main() {
    for (int i = 0; i < 26; i++) idOf[i] = -1;
    for (int i = 0; i < 3; i++) {
        if (!(cin >> S[i])) return 0;
        for (size_t j = 0; j < S[i].size(); j++) {
            int c = S[i][j] - 'a';
            if (idOf[c] < 0) { idOf[c] = (int)ord.size(); ord.push_back(c); }
        }
    }
    L = (int)ord.size();
    if (L > 10) { printf("UNSOLVABLE\n"); return 0; }
    if (!dfs(0)) { printf("UNSOLVABLE\n"); return 0; }
    printf("%lld\n%lld\n%lld\n", val[0], val[1], val[2]);
    return 0;
}
