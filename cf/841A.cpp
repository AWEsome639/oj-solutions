#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, k;
    string s;
    cin >> n >> k >> s;
    vector<int> freq(26,0);
    for(char c : s) freq[c-'a']++;
    for(int f : freq) {
        if(f > k) {
            cout << "NO\n";
            return 0;
        }
    }
    cout << "YES\n";
    return 0;
}