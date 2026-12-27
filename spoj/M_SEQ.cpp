#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        // G(n) = 2 + 1/n
        double res = 2.0 + 1.0 / n;
        printf("%.8f\n", res);
    }
    return 0;
}
