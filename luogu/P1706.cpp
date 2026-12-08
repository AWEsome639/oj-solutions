#include <cstdio>
#include <algorithm>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    int a[10];
    for (int i = 0; i < n; ++i) a[i] = i + 1;
    do {
        for (int i = 0; i < n; ++i) printf("%5d", a[i]);
        printf("\n");
    } while (std::next_permutation(a, a + n));
    return 0;
}
