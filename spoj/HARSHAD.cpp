#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 1;

bool is_prime[N];
bool is_gen[N];
bool is_devlali_prime[N];
int prefix_cnt[N];

int digit_sum(int x) {
    int s = 0;
    while (x) { s += x%10; x/=10; }
    return s;
}

int main() {
    ios::sync_with_stdio(0); cin.tie(0);

    // Sieve of Eratosthenes
    fill(is_prime, is_prime+N, true);
    is_prime[0] = is_prime[1] = false;
    for (int i=2;i*i<N;++i) {
        if (is_prime[i]) {
            for (int j=i*i;j<N;j+=i)
                is_prime[j] = false;
        }
    }

    // Mark generated numbers
    for (int r=1;r<N;++r) {
        int m = r + digit_sum(r);
        if (m<N) is_gen[m] = true;
    }

    // Mark devlali primes and build prefix sum
    for (int i=2; i<N; ++i) {
        if (is_prime[i] && !is_gen[i])
            is_devlali_prime[i] = true;
    }
    for (int i=1;i<N;++i) {
        prefix_cnt[i] = prefix_cnt[i-1] + is_devlali_prime[i];
    }

    int Q; cin >> Q;
    while (Q--) {
        int A,B;
        cin >> A >> B;
        if (A==0) A=1;
        cout << (prefix_cnt[B] - prefix_cnt[A-1]) << '\n';
    }
    return 0;
}