#include <bits/stdc++.h>
using namespace std;

// 判断一个数是否为素数
bool is_prime(int x) {
    if (x < 2) return false;
    for (int i = 2; i * i <= x; ++i) {
        if (x % i == 0) return false;
    }
    return true;
}

// 反转一个整数
int reverse_number(int x) {
    int reversed = 0;
    while (x > 0) {
        reversed = reversed * 10 + x % 10;
        x /= 10;
    }
    return reversed;
}

// 主函数
int main() {
    int M, N;
    cin >> M >> N;

    vector<int> true_primes;

    for (int i = M; i <= N; ++i) {
        if (is_prime(i)) {
            int reversed = reverse_number(i);
            if (is_prime(reversed)) {
                true_primes.push_back(i);
            }
        }
    }

    if (true_primes.empty()) {
        cout << "No" << endl;
    } else {
        for (size_t i = 0; i < true_primes.size(); ++i) {
            if (i > 0) cout << ",";
            cout << true_primes[i];
        }
        cout << endl;
    }

    return 0;
}
