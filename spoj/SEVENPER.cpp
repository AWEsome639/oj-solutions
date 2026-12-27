#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // mapping of reserved characters to their replacements
    map<char, string> rep = {
        {' ', "%20"},
        {'!', "%21"},
        {'$', "%24"},
        {'%', "%25"},
        {'(', "%28"},
        {')', "%29"},
        {'*', "%2a"}
    };
    string line;
    while (getline(cin, line)) {
        // strip trailing \r if present
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == "#") break;
        for (char c : line) {
            if (rep.count(c)) {
                cout << rep[c];
            } else {
                cout << c;
            }
        }
        cout << '\n';
    }
    return 0;
}
