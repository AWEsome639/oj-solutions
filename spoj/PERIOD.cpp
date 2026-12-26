#include <bits/stdc++.h>
using namespace std;

static int pi_[1000005];
static char s[1000005];

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; tc++) {
        int N;
        scanf("%d", &N);
        scanf("%s", s);
        int n = (int)strlen(s);
        pi_[0] = 0;
        for (int i = 1; i < n; i++) {
            int j = pi_[i - 1];
            while (j > 0 && s[i] != s[j]) j = pi_[j - 1];
            if (s[i] == s[j]) j++;
            pi_[i] = j;
        }
        out += "Test case #";
        out += to_string(tc);
        out += "\n";
        for (int i = 1; i < n; i++) {
            int L = i + 1;
            int p = L - pi_[i];
            if (L % p == 0 && L / p > 1) {
                out += to_string(L);
                out.push_back(' ');
                out += to_string(L / p);
                out.push_back('\n');
            }
        }
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
