#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    string s;
    cin >> n >> s;
    map<string, int> freq;
    string res = "";
    int max_count = 0;
    for (int i = 0; i < n-1; ++i) {
        string two = s.substr(i,2);
        freq[two]++;
        if (freq[two] > max_count) {
            max_count = freq[two];
            res = two;
        }
    }
    cout << res << endl;
    return 0;
}