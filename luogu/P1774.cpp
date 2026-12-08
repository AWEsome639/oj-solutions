// P1774 最接近神的人：最少相邻交换次数 = 逆序对数（归并排序统计）
#include <cstdio>
static long long a[500005], tmp[500005];
static long long inv;
static void ms(long long *v, int l, int r) {
    if (r - l <= 1) return;
    int m = (l + r) >> 1;
    ms(v, l, m); ms(v, m, r);
    int i = l, j = m, k = l;
    while (i < m && j < r) {
        if (v[i] <= v[j]) tmp[k++] = v[i++];
        else { inv += (m - i); tmp[k++] = v[j++]; }
    }
    while (i < m) tmp[k++] = v[i++];
    while (j < r) tmp[k++] = v[j++];
    for (k = l; k < r; ++k) v[k] = tmp[k];
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) scanf("%lld", &a[i]);
    inv = 0;
    ms(a, 0, n);
    printf("%lld\n", inv);
    return 0;
}
