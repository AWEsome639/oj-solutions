#include <bits/stdc++.h>
using namespace std;
int main() {
    int K, X;
    if (scanf("%d %d", &K, &X) != 2) return 0;
    puts(500 * K >= X ? "Yes" : "No");
    return 0;
}
