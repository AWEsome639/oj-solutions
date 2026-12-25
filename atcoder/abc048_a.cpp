#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    string a, s, c;
    cin >> a >> s >> c;
    // Output abbreviation: 'A' + s[0] + 'C'
    cout << 'A' << (char)toupper(s[0]) << 'C' << endl;
    return 0;
}
