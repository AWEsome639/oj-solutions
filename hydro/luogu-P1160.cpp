#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    // Doubly linked list stored in arrays, 0 means "no node".
    vector<int> lef(n + 1, 0), rig(n + 1, 0);
    vector<char> gone(n + 1, 0);
    int head = 1;

    for (int i = 2; i <= n; ++i) {
        int k, p;
        scanf("%d %d", &k, &p);
        if (p == 0) {
            // Put i on the left of k.
            int l = lef[k];
            lef[i] = l;
            rig[i] = k;
            lef[k] = i;
            if (l != 0) rig[l] = i;
            else head = i;
        } else {
            // Put i on the right of k.
            int r = rig[k];
            rig[i] = r;
            lef[i] = k;
            rig[k] = i;
            if (r != 0) lef[r] = i;
        }
    }

    int m;
    scanf("%d", &m);
    for (int j = 0; j < m; ++j) {
        int x;
        scanf("%d", &x);
        if (gone[x]) continue;  // Already removed, ignore this command.
        gone[x] = 1;
        int l = lef[x], r = rig[x];
        if (l != 0) rig[l] = r;
        else head = r;
        if (r != 0) lef[r] = l;
    }

    // Walk from the head to the tail.
    bool first = true;
    for (int cur = head; cur != 0; cur = rig[cur]) {
        if (!first) putchar(' ');
        first = false;
        printf("%d", cur);
    }
    putchar('\n');
    return 0;
}
