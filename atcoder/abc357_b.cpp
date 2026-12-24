#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string S;
    if (!(cin >> S)) return 0;
    int up = 0, low = 0;
    for (char c : S) { if (isupper((unsigned char)c)) ++up; else ++low; }
    if (up > low) for (char& c : S) c = toupper((unsigned char)c);
    else for (char& c : S) c = tolower((unsigned char)c);
    cout << S << "\n";
    return 0;
}
