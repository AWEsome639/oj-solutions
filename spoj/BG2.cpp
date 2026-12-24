#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        static char buf[100005];
        scanf("%s", buf);
        int cnt = 0;
        for (int i = 0; buf[i] && buf[i + 1]; ++i)
            if (buf[i] == '1' && buf[i + 1] == '0') ++cnt;
        out += (cnt & 1) ? "Alice\n" : "Bob\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
