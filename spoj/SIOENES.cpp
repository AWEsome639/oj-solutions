#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 10000000;
vector<int> prime_count(MAX_N + 1);

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int T;
    cin >> T;
    vector<int> queries(T);
    int max_n = 0;
    for (int i = 0; i < T; ++i) {
        cin >> queries[i];
        if (queries[i] > max_n)
            max_n = queries[i];
    }

    vector<bool> is_prime(max_n + 1, true);
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= max_n; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= max_n; j += i) {
                is_prime[j] = false;
            }
        }
    }

    for (int i = 1; i <= max_n; ++i) {
        prime_count[i] = prime_count[i - 1] + (is_prime[i] ? 1 : 0);
    }

    for (int i = 0; i < T; ++i) {
        cout << prime_count[queries[i]] << "\n";
    }
    return 0;
}