#include <bits/stdc++.h>
using namespace std;

// Check if a string is a palindrome
bool is_palindrome(const string& s) {
    int n = s.size();
    for(int i = 0; i < n/2; ++i) {
        if(s[i] != s[n-1-i]) return false;
    }
    return true;
}

int main() {
    string S;
    cin >> S;
    int N = S.size();

    // First check: S is a palindrome
    if(!is_palindrome(S)) {
        cout << "No" << endl;
        return 0;
    }

    // Second check: S[0..(N-1)/2-1] is a palindrome
    string left = S.substr(0, (N-1)/2);
    if(!is_palindrome(left)) {
        cout << "No" << endl;
        return 0;
    }

    // Third check: S[(N+3)/2-1..N-1] is a palindrome
    string right = S.substr((N+3)/2-1, N - ((N+3)/2-1));
    if(!is_palindrome(right)) {
        cout << "No" << endl;
        return 0;
    }

    cout << "Yes" << endl;
    return 0;
}
