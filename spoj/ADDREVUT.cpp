#include <bits/stdc++.h>
using namespace std;

// Reverse the digits of n
unsigned long long reverse_num(unsigned long long n) {
    unsigned long long rev = 0;
    while (n) {
        rev = rev * 10 + n % 10;
        n /= 10;
    }
    return rev;
}

// Check if n is a palindrome
bool is_palindrome(unsigned long long n) {
    return n == reverse_num(n);
}

int main() {
    int N;
    cin >> N;
    while (N--) {
        unsigned long long P;
        cin >> P;
        int cnt = 0;
        while (!is_palindrome(P)) {
            unsigned long long rev = reverse_num(P);
            P += rev;
            ++cnt;
        }
        cout << cnt << " " << P << endl;
    }
    return 0;
}
