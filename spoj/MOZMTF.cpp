#include <bits/stdc++.h>
using namespace std;
int main() {
    string s;
    int m;
    cin >> s >> m;
    int sum = 0;
    for(char c : s) sum += c - '0';
    int d = m - sum;
    char dc = d + '0';
    int n = s.size(), pos = n;
    for(int i = 0; i < n; ++i) {
        if(s[i] - '0' < d) {
            pos = i;
            break;
        }
    }
    s.insert(s.begin()+pos, dc);
    cout << s << '\n';
    return 0;
}