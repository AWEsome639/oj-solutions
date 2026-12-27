#include <bits/stdc++.h>
using namespace std;

// Fast input
inline void fast_read_string(string &s) {
    s.clear();
    char c = getchar_unlocked();
    while (c == '\n' || c == '\r') c = getchar_unlocked();
    while (c != '\n' && c != '\r' && c != EOF) {
        s += c;
        c = getchar_unlocked();
    }
}

int main() {
    int T;
    scanf("%d", &T);
    string S;
    while (T--) {
        fast_read_string(S);
        bool seen[256] = {0};
        int cnt = 0;
        for (char c : S) {
            unsigned char uc = (unsigned char)c;
            if (!seen[uc]) {
                seen[uc] = true;
                ++cnt;
            }
        }
        printf("%d\n", cnt);
    }
    return 0;
}
