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
    int N;
    int X;
    scanf("%d %d", &N, &X);
    vector<int> xs(N);
    for (int i = 0; i < N; ++i) {
        scanf("%d", &xs[i]);
    }
    int res = abs(xs[0] - X);
    for (int i = 1; i < N; ++i) {
        res = gcd(res, abs(xs[i] - X));
    }
    printf("%d\n", res);
    return 0;
}
