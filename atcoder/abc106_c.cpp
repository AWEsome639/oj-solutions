#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    string S;
    long long K;
    cin >> S >> K;
    int n = (int)S.size();
    // leadingOnes = number of original leading '1' characters.
    // Each '1' never changes, and the first digit d > '1' expands to
    // d^(5*10^15) copies of itself, which is far more than 10^18.
    // Therefore positions 1..leadingOnes stay '1', and every later
    // position up to K <= 10^18 contains that digit d.
    int leadingOnes = 0;
    while (leadingOnes < n && S[leadingOnes] == '1') leadingOnes++;
    if (K <= leadingOnes) {
        cout << '1' << '\n';
    } else {
        // K > leadingOnes implies leadingOnes < n (if all ones, K <= n = leadingOnes)
        cout << S[leadingOnes] << '\n';
    }
    return 0;
}
