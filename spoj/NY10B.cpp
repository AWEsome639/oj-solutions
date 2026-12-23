#include <bits/stdc++.h>
using namespace std;

int main() {
    int P;
    if (scanf("%d", &P) != 1) return 0;
    while (P-- > 0) {
        int id;
        long long B, X, Y;
        scanf("%d %lld %lld %lld", &id, &B, &X, &Y);
        long long res = 0;
        long long place = 1;
        while (X > 0 || Y > 0) {
            long long d = (X % B + Y % B) % B;
            res += d * place;
            place *= B;
            X /= B;
            Y /= B;
        }
        printf("%d %lld\n", id, res);
    }
    return 0;
}
