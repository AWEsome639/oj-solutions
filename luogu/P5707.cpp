#include <cstdio>

int main() {
    int s, v;
    if (scanf("%d %d", &s, &v) != 2) return 0;
    int walk = (s + v - 1) / v;   /* ceil(s / v) minutes */
    int t = 8 * 60 - 10 - walk;   /* must arrive by 08:00, plus 10 min sorting */
    t = ((t % 1440) + 1440) % 1440;
    printf("%02d:%02d\n", t / 60, t % 60);
    return 0;
}
