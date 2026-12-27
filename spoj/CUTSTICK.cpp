#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    while (cin >> n) {
        vector<int> fib = {1, 1};
        while (true) {
            int next = fib[fib.size()-1] + fib[fib.size()-2];
            if (next > n + 1) break;
            fib.push_back(next);
        }
        cout << (int)fib.size() - 2 << '\n';
    }
    return 0;
}
