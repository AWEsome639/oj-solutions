#include <bits/stdc++.h>
using namespace std;

int breakNum(int x) {
    int s = 0;
    while (x > 0) {
        int d = x % 10;
        s += d * d;
        x /= 10;
    }
    return s;
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // A non-happy number always falls into a cycle, so we can just remember
    // the values already seen. The reachable range is tiny (<= 81*10 = 810
    // after the first break), so a small boolean table is enough.
    vector<bool> seen(1000, false);

    int steps = 0;
    while (n != 1) {
        if (n < (int)seen.size() && seen[n]) {
            printf("-1\n");
            return 0;
        }
        if (n < (int)seen.size()) seen[n] = true;
        n = breakNum(n);
        steps++;
        // Safety net: by pigeonhole the cycle must be found long before this.
        if (steps > 10000) {
            printf("-1\n");
            return 0;
        }
    }
    printf("%d\n", steps);
    return 0;
}
