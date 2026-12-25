#include <bits/stdc++.h>
using namespace std;

// Function to compute gcd of two numbers
int gcd(int a, int b) {
    while (b) {
        int t = a % b;
        a = b;
        b = t;
    }
    return a;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for(int i=0; i<n; ++i) scanf("%d", &a[i]);

    // Precompute prefix and suffix gcds
    vector<int> prefix(n+1, 0), suffix(n+1, 0);
    for(int i=0; i<n; ++i) {
        prefix[i+1] = gcd(prefix[i], a[i]);
    }
    for(int i=n-1; i>=0; --i) {
        suffix[i] = gcd(suffix[i+1], a[i]);
    }

    int ans = 0;
    for(int i=0; i<n; ++i) {
        // GCD of all except a[i]
        int g = gcd(prefix[i], suffix[i+1]);
        // We can replace a[i] with g, so the GCD of all will be g
        ans = max(ans, g);
    }
    printf("%d\n", ans);
    return 0;
}
