#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> totals(n);
    for(int i = 0; i < n; ++i) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        totals[i] = a + b + c + d;
    }
    int thomas = totals[0];
    int rank = 1;
    for(int i = 1; i < n; ++i)
        if(totals[i] > thomas)
            ++rank;
    cout << rank << endl;
    return 0;
}