#include <bits/stdc++.h>
using namespace std;

int main() {
    char S[600], T[600];
    string out;
    while (scanf("%s %s", S, T) == 2) {
        if (S[0] == '*' && S[1] == '\0') break;
        int n = (int)strlen(S);
        int cnt = 0;
        bool prev = false;
        for (int i = 0; i < n; i++) {
            bool diff = (S[i] != T[i]);
            if (diff && !prev) cnt++;
            prev = diff;
        }
        out += to_string(cnt);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
