#include <bits/stdc++.h>
using namespace std;

// Generate Fibonacci numbers up to 2000
int main() {
    vector<int> fib;
    fib.push_back(2); // F(3)
    fib.push_back(3); // F(4)
    while (true) {
        int sz = fib.size();
        int nxt = fib[sz-1] + fib[sz-2];
        if (nxt > 2000) break;
        fib.push_back(nxt);
    }
    for (size_t i = 0; i < fib.size(); ++i) {
        if (i) cout << ' ';
        cout << fib[i];
    }
    cout << endl;
    return 0;
}
