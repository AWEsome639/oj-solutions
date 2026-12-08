// P5709 Apples Prologue: she has m apples, each takes t minutes to eat,
// and s minutes have passed. Print how many apples are still whole.
// Special case t == 0: she eats everything at once, answer is 0 and never negative.
#include <cstdio>
int main() {
    int m, t, s;
    if (scanf("%d %d %d", &m, &t, &s) != 3) return 0;
    int ans;
    if (t == 0) {
        ans = 0;
    } else {
        int eaten = (s + t - 1) / t;
        ans = m - eaten;
        if (ans < 0) ans = 0;
    }
    printf("%d\n", ans);
    return 0;
}
