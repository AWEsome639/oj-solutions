#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string a, b;
    while (getline(cin, a)) {
        if (!getline(cin, b)) break;
        if (!a.empty() && a.back() == '\r') a.pop_back();
        if (!b.empty() && b.back() == '\r') b.pop_back();
        int ca[26] = {0}, cb[26] = {0};
        for (char c : a) if (c >= 'a' && c <= 'z') ca[c - 'a']++;
        for (char c : b) if (c >= 'a' && c <= 'z') cb[c - 'a']++;
        string res;
        for (int i = 0; i < 26; ++i) res.append(min(ca[i], cb[i]), (char)('a' + i));
        printf("%s\n", res.c_str());
    }
    return 0;
}
