#include <bits/stdc++.h>
using namespace std;
int main() {
    int N, S, J, D;
    string out;
    while (scanf("%d %d %d %d", &N, &S, &J, &D) == 4) {
        static char buf[100005];
        scanf("%s", buf);
        int setsA = 0, setsB = 0, ga = 0, gb = 0;
        for (int i = 0; i < N; ++i) {
            if (buf[i] == 'A') ++ga; else ++gb;
            if (setsA == S || setsB == S) continue;
            bool winA = (ga >= J && ga - gb >= D);
            bool winB = (gb >= J && gb - ga >= D);
            if (winA) { ++setsA; ga = gb = 0; }
            else if (winB) { ++setsB; ga = gb = 0; }
        }
        out += to_string(setsA) + " " + to_string(setsB) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
