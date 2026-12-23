#include <bits/stdc++.h>
using namespace std;
int main() {
    char buf[256];
    if (scanf("%s", buf) != 1) return 0;
    string s = buf;
    int cntA = 0, cntC = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        if (i == 0 || s[i - 1] == '|') {
            char ch = s[i];
            if (ch == 'A' || ch == 'D' || ch == 'E') ++cntA;
            else if (ch == 'C' || ch == 'F' || ch == 'G') ++cntC;
        }
    }
    char last = s.back();
    if (cntA > cntC) puts("A-mol");
    else if (cntC > cntA) puts("C-dur");
    else puts(last == 'A' ? "A-mol" : "C-dur");
    return 0;
}
