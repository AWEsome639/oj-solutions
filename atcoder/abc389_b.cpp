#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long X;
    if (!(cin >> X)) return 0;
    long long fact = 1;
    int N = 1;
    while (fact < X) {
        ++N;
        fact *= N;
    }
    cout << N << "\n";
    return 0;
}
