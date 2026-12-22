#include <bits/stdc++.h>
using namespace std;
int main() {
    char s, e;
    cin >> s >> e;
    vector<char> res;
    char c = s;
    do {
        res.push_back(c);
        c = (c == 'z') ? 'a' : c + 1;
    } while (res.back() != e);
    for (size_t i = 0; i < res.size(); ++i) {
        if (i) cout << " ";
        cout << res[i];
    }
    cout << endl;
    return 0;
}