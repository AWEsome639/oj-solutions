#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    for (int tc = 1; tc <= T; ++tc) {
        int N;
        scanf("%d", &N);
        int ans = -1;
        int maxX = N - 5;
        if (maxX >= 3) {
            int x = maxX - (maxX % 3);
            while (x >= 3) {
                if ((N - x) % 5 == 0) { ans = x; break; }
                x -= 3;
            }
        }
        out += "Case " + to_string(tc) + ": " + to_string(ans) + "\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
