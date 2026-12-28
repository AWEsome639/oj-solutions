#include <bits/stdc++.h>
using namespace std;

bool isNearPalindrome(const string& s) {
    int len = (int)s.size();
    int mism = 0;
    for (int i = 0; i < len / 2; ++i) {
        if (s[i] != s[len - 1 - i]) mism++;
    }
    if (mism == 1) return true;
    if (mism == 0 && (len % 2 == 1)) return true;
    return false;
}

bool isDoubleNearPalindrome(const string& w) {
    int n = (int)w.size();
    for (int k = 1; k < n; ++k) {
        string left = w.substr(0, k);
        string right = w.substr(k);
        if (isNearPalindrome(left) && isNearPalindrome(right)) return true;
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string all;
    string line;
    while (getline(cin, line)) {
        all += line;
        all += '\n';
    }

    size_t pos = all.find("*END*");
    if (pos != string::npos) {
        all = all.substr(0, pos);
    }

    vector<string> words;
    string cur;
    for (char c : all) {
        if (c >= 'A' && c <= 'Z') {
            cur.push_back(c);
        } else {
            if (!cur.empty()) {
                words.push_back(cur);
                cur.clear();
            }
        }
    }
    if (!cur.empty()) words.push_back(cur);

    for (const string& w : words) {
        if (isDoubleNearPalindrome(w)) {
            cout << w << " is a double near palindrome.\n";
        } else {
            cout << w << " is not a double near palindrome.\n";
        }
    }

    return 0;
}
