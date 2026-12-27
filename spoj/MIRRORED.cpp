#include <bits/stdc++.h>
using namespace std;

// Check if the given pair is a mirrored pair
bool is_mirrored_pair(const string& s) {
    if (s.size() != 2) return false;
    return (s == "bd" || s == "db" || s == "pq" || s == "qp");
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Ready" << endl;
    string line;
    while (getline(cin, line)) {
        // Remove trailing '\r' if present (for Windows line endings)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        // Stop if line is exactly two spaces
        if (line == "  ") break;
        if (is_mirrored_pair(line)) {
            cout << "Mirrored pair" << endl;
        } else {
            cout << "Ordinary pair" << endl;
        }
    }
    return 0;
}
