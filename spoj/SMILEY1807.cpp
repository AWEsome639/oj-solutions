#include <bits/stdc++.h>
using namespace std;
int main() {
    static char buf[1000005];
    if (scanf("%s", buf) != 1) return 0;
    int b1 = 0, b2 = -1000000000, b3 = -1000000000, b4 = -1000000000;
    for (int i = 0; buf[i]; ++i) {
        char ch = buf[i];
        if (ch == '1') {
            ++b1;
        } else if (ch == '8') {
            int base = max(b1, b2);
            if (base >= 1) b2 = base + 1;
        } else if (ch == '0') {
            int base = max(b2, b3);
            if (base >= 2) b3 = base + 1;
        } else if (ch == '7') {
            int base = max(b3, b4);
            if (base >= 3) b4 = base + 1;
        }
    }
    printf("%d\n", b4 > 0 ? b4 : 0);
    return 0;
}
