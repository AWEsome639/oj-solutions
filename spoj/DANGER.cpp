#include <bits/stdc++.h>
using namespace std;
int main() {
    char s[128];
    string out;
    while (scanf("%127s", s) == 1) {
        if (strcmp(s, "00e0") == 0) break;
        int x = s[0] - '0';
        int y = s[1] - '0';
        int z = 0;
        for (char *p = s + 2; *p; ++p) {
            if (*p >= '0' && *p <= '9') z = z * 10 + (*p - '0');
        }
        long long n = (long long)(x * 10 + y);
        for (int i = 0; i < z; ++i) n *= 10LL;
        long long p = 1;
        while (p * 2 <= n) p *= 2;
        long long ans = 2 * (n - p) + 1;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
