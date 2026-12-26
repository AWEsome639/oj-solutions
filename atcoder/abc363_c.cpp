#include <bits/stdc++.h>
using namespace std;

// ABC363 C: count distinct permutations of S having no palindromic substring
// of length K. Backtrack over character frequencies (so duplicates are not
// overcounted). When placing a character at position pos, only the length-K
// window ending at pos can become a newly formed palindrome; prune if so.
int N, K;
string cur;
int cntCh[26];
long long answer = 0;

void dfs(int pos) {
    if (pos == N) {
        ++answer;
        return;
    }
    for (int c = 0; c < 26; ++c) {
        if (cntCh[c] == 0) continue;
        cur[pos] = char('a' + c);
        if (pos + 1 >= K) {
            int l = pos - K + 1, r = pos;
            bool pal = true;
            while (l < r) {
                if (cur[l] != cur[r]) { pal = false; break; }
                ++l; --r;
            }
            if (pal) continue; // forbidden length-K palindromic suffix
        }
        --cntCh[c];
        dfs(pos + 1);
        ++cntCh[c];
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> K;
    string S;
    cin >> S;
    for (char ch : S) ++cntCh[ch - 'a'];
    cur.assign(N, ' ');
    dfs(0);
    cout << answer << '\n';
    return 0;
}
