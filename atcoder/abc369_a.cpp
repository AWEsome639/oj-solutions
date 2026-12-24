#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long A, B;
    if (!(cin >> A >> B)) return 0;
    set<long long> xs;
    xs.insert(2 * A - B);
    xs.insert(2 * B - A);
    if ((A + B) % 2 == 0) xs.insert((A + B) / 2);
    cout << xs.size() << "\n";
    return 0;
}
