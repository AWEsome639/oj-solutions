// Luogu P1098 String expansion (NOIP 2007 senior group)
// Expand "a-b" style shortcuts: both sides must be the same class
// (lowercase letters or digits) with right > left. p1 picks the fill
// (1 lower, 2 upper, 3 stars), p2 the repeat count, p3 the order.
// Adjacent neighbours only drop the dash; reversed pairs keep it.
#include <cstdio>
#include <string>
#include <cstring>
using namespace std;
int main() {
    int p1, p2, p3;
    if (scanf("%d %d %d", &p1, &p2, &p3) != 3) return 0;
    char buf[1005];
    if (scanf("%1000s", buf) != 1) return 0;
    string s = buf;
    int len = (int)s.size();
    for (int i = 0; i < len; i++) {
        if (s[i] == '-' && i > 0 && i + 1 < len) {
            char l = s[i - 1], r = s[i + 1];
            bool letter = (l >= 'a' && l <= 'z' && r >= 'a' && r <= 'z');
            bool digit = (l >= '0' && l <= '9' && r >= '0' && r <= '9');
            if ((letter || digit) && r > l) {
                if (r == l + 1) continue;
                for (int k = 1; k < r - l; k++) {
                    int step = (p3 == 1) ? k : (r - l - k);
                    char c = (char)(l + step);
                    char out = c;
                    if (p1 == 2 && letter) out = (char)(c - 'a' + 'A');
                    if (p1 == 3) out = '*';
                    for (int t = 0; t < p2; t++) putchar(out);
                }
                continue;
            }
        }
        putchar(s[i]);
    }
    putchar('\n');
    return 0;
}
