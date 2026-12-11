#include <cstdio>
int B, n;
char dig(int d) { return d < 10 ? char('0' + d) : char('A' + d - 10); }
char buf[64];
void gen(int left, int rev) {
    if (left == 0) { buf[n] = 0; puts(buf); return; }
    if (!rev) {
        for (int d = 0; d < B; d++) {
            buf[n - left] = dig(d);
            gen(left - 1, d & 1);
        }
    } else {
        for (int d = B - 1; d >= 0; d--) {
            buf[n - left] = dig(d);
            gen(left - 1, !(d & 1));
        }
    }
}
int main() {
    scanf("%d %d", &n, &B);
    gen(n, 0);
    return 0;
}
