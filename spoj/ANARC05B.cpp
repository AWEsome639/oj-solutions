#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n1;
    while (scanf("%d", &n1) == 1 && n1 != 0) {
        vector<int> a(n1);
        for (int i = 0; i < n1; ++i) scanf("%d", &a[i]);
        int n2;
        scanf("%d", &n2);
        vector<int> b(n2);
        for (int i = 0; i < n2; ++i) scanf("%d", &b[i]);
        int i = 0, j = 0;
        ll sumA = 0, sumB = 0, total = 0;
        while (i < n1 && j < n2) {
            if (a[i] < b[j]) { sumA += a[i++]; }
            else if (a[i] > b[j]) { sumB += b[j++]; }
            else {
                total += max(sumA, sumB) + a[i];
                sumA = sumB = 0;
                ++i; ++j;
            }
        }
        while (i < n1) sumA += a[i++];
        while (j < n2) sumB += b[j++];
        total += max(sumA, sumB);
        printf("%lld\n", total);
    }
    return 0;
}
