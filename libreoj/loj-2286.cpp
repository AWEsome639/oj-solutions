#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;

inline u32 next_integer(u32 x) {
    x ^= x << 13;
    x ^= x >> 17;
    x ^= x << 5;
    return x;
}

u32 binom(int q, int k) {
    if (k < 0 || k > q) return 0;
    vector<int> primes;
    vector<bool> comp(q + 1, false);
    for (int i = 2; i <= q; i++) {
        if (!comp[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= q; j += i) comp[j] = true;
        }
    }
    u32 res = 1;
    for (int p : primes) {
        int e = 0;
        long long pp = p;
        while (pp <= q) {
            e += q / pp - k / pp - (q - k) / pp;
            pp *= p;
        }
        for (int i = 0; i < e; i++) res *= (u32)p;
    }
    return res;
}

void task1() {
    int n;
    u32 seed;
    scanf("%d %u", &n, &seed);
    vector<u32> a(n);
    for (int i = 0; i < n; i++) {
        seed = next_integer(seed);
        a[i] = seed;
    }
    sort(a.begin(), a.end());
    u32 ret = (u32)(n * 4u);
    u32 x = 23333333u;
    for (int i = 0; i < n; i++) {
        ret = ret ^ (a[i] + x);
        x = next_integer(x);
    }
    printf("%u\n", ret);
}

void task2() {
    int n, q;
    scanf("%d %d", &n, &q);
    string s1, s2;
    char buf[300005];
    scanf("%s", buf); s1 = buf;
    scanf("%s", buf); s2 = buf;
    vector<u32> ans(q);
    for (int i = 0; i < q; i++) {
        int x, y, l;
        scanf("%d %d %d", &x, &y, &l);
        u32 w = 0;
        for (int k = 0; k < l; k++) {
            int a = s1[x+k] - '0', b = s2[y+k] - '0';
            if ((a - b + 3) % 3 == 2) w++;
        }
        ans[i] = w;
    }
    u32 ret = (u32)(q * 4u);
    u32 x = 23333333u;
    for (int i = 0; i < q; i++) {
        ret = ret ^ (ans[i] + x);
        x = next_integer(x);
    }
    printf("%u\n", ret);
}

void task3() {
    int n;
    scanf("%d", &n);
    char buf[300005];
    scanf("%s", buf);
    int op = 0, cl = 0, q = 0;
    for (int i = 0; i < n; i++) {
        if (buf[i] == '(') op++;
        else if (buf[i] == ')') cl++;
        else q++;
    }
    if (n % 2) { printf("0\n"); return; }
    int need = n / 2 - op;
    if (need < 0 || need > q) { printf("0\n"); return; }
    u32 f = binom(q, need) - binom(q, need - 1);
    printf("%u\n", f);
}

int main() {
    int task_id;
    scanf("%d", &task_id);
    if (task_id == 1) task1();
    else if (task_id == 2) task2();
    else task3();
    return 0;
}
// Time: O(n log n + n log n), Memory: O(n)
