#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    char name[16];
    while (T--) {
        int N;
        scanf("%d", &N);
        int lxhCount = 0;
        for (int i = 0; i < N; i++) {
            scanf("%s", name);
            if (name[0] == 'l' && name[1] == 'x' && name[2] == 'h' && name[3] == '\0') lxhCount++;
        }
        if (lxhCount % 2 == 0) out += "hhb\n";
        else out += "lxh\n";
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
