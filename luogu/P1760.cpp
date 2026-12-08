// P1760 通天之汉诺塔：经典 Hanoi 最少步数 = 2^n − 1
// n ≤ 15000 ⇒ 约 4516 位十进制，用 10^9 进制高精度
#include <cstdio>
#include <vector>
using namespace std;
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<long long> a;
    a.push_back(1);
    for (int i = 0; i < n; ++i) {
        long long carry = 0;
        for (size_t k = 0; k < a.size(); ++k) {
            long long v = a[k] * 2 + carry;
            a[k] = v % 1000000000LL;
            carry = v / 1000000000LL;
        }
        while (carry) { a.push_back(carry % 1000000000LL); carry /= 1000000000LL; }
    }
    // 减 1
    size_t k = 0;
    while (k < a.size() && a[k] == 0) { a[k] = 999999999LL; ++k; }
    if (k < a.size()) --a[k];
    while (a.size() > 1 && a.back() == 0) a.pop_back();
    printf("%lld", a.back());
    for (int i = (int)a.size() - 2; i >= 0; --i) printf("%09lld", a[i]);
    printf("\n");
    return 0;
}
