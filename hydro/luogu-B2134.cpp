#include <bits/stdc++.h>
using namespace std;

// 判断一个数是否是质数
bool is_prime(int n) {
    if (n < 2) return false;
    for (int i = 2; i * i <= n; ++i) {
        if (n % i == 0) return false;
    }
    return true;
}

int main() {
    int S;
    cin >> S;

    int max_product = 0;

    // 遍历所有可能的质数对
    for (int p1 = 2; p1 <= S / 2; ++p1) {
        int p2 = S - p1;
        if (is_prime(p1) && is_prime(p2)) {
            max_product = max(max_product, p1 * p2);
        }
    }

    cout << max_product << endl;
    return 0;
}
