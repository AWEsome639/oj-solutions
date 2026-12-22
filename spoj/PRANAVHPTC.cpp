#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    while(T--) {
        int N, A, B;
        cin >> N >> A >> B;
        int d = abs(A - B);
        cout << min(d, N - d) << endl;
    }
    return 0;
}