#include <bits/stdc++.h>
using namespace std;

// Check if a string is palindrome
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
    int n = S.size();

    // Count trailing 'a's
    int cnt_trail = 0;
    for(int i = n-1; i >= 0 && S[i] == 'a'; --i) {
        ++cnt_trail;
    }

    // Count leading 'a's
    int cnt_lead = 0;
    for(int i = 0; i < n && S[i] == 'a'; ++i) {
        ++cnt_lead;
    }

    // If leading 'a's > trailing 'a's, impossible
    if(cnt_lead > cnt_trail) {
        cout << "No\n";
        return 0;
    }

    // Add (cnt_trail - cnt_lead) 'a's to the front
    string T(cnt_trail - cnt_lead, 'a');
    T += S;

    if(is_palindrome(T)) {
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }
    return 0;
}
