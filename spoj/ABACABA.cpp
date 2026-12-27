#include <bits/stdc++.h>
// ABACABA pattern generator
// S(1) = "A"
// S(k) = S(k-1) + char('A'+k-1) + S(k-1)

using namespace std;

void generate(int n, string &res) {
    if (n == 1) {
        res += 'A';
        return;
    }
    generate(n - 1, res);
    res += char('A' + n - 1);
    generate(n - 1, res);
}

int main() {
    int N;
    cin >> N;
    string ans;
    ans.reserve((1 << N) - 1); // Preallocate for efficiency
    generate(N, ans);
    cout << ans;
    return 0;
}
