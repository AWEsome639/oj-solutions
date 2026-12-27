#include <bits/stdc++.h>
using namespace std;

// PERBITS - Persistent Bits
// For each dataset, simulate the sequence and track OR/AND of all visited values.

int main() {
    string line;
    while (getline(cin, line)) {
        if (line.empty()) continue;
        istringstream iss(line);
        int A, B, C, S;
        iss >> A;
        if (A == 0) break;
        iss >> B >> C >> S;
        bool visited[65536] = {};
        unsigned orv = 0, andv = 0xFFFF;
        unsigned x = S;
        while (!visited[x]) {
            visited[x] = true;
            orv |= x;
            andv &= x;
            x = (unsigned(A) * x + B) % C;
        }
        string res;
        for (int b = 15; b >= 0; --b) {
            if (((orv >> b) & 1) == 0)
                res += '0';
            else if (((andv >> b) & 1) == 1)
                res += '1';
            else
                res += '?';
        }
        cout << res << '\n';
    }
    return 0;
}
