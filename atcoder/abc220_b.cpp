#include <bits/stdc++.h>
using namespace std;

// Function to convert a string in base-k to decimal integer
long long basek_to_decimal(const string& s, int k) {
    long long res = 0;
    for (char c : s) {
        res = res * k + (c - '0');
    }
    return res;
}

int main() {
    int K;
    string A, B;
    cin >> K >> A >> B;
    long long a = basek_to_decimal(A, K);
    long long b = basek_to_decimal(B, K);
    cout << a * b << endl;
    return 0;
}
