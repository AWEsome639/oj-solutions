#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    static int a[100005];        // the number drawn by each cow
    static int freq[1000001];    // freq[v] = how many cows drew value v
    static int divCnt[1000001];  // divCnt[m] = sum of freq[d] over all d dividing m

    int maxv = 0;
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        freq[a[i]]++;
        if (a[i] > maxv) maxv = a[i];
    }

    // Sieve style: for each present value d, add its count to every multiple of d.
    for (int d = 1; d <= maxv; d++) {
        if (freq[d] == 0) continue;
        for (int m = d; m <= maxv; m += d) {
            divCnt[m] += freq[d];
        }
    }

    for (int i = 0; i < n; i++) {
        // Subtract 1 to exclude the cow herself, since she does not pat herself.
        printf("%d\n", divCnt[a[i]] - 1);
    }
    return 0;
}
