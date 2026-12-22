#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, d;
    cin >> n >> d;
    vector<int> a(n);
    int sum = 0;
    for(int i = 0; i < n; ++i) {
        cin >> a[i];
        sum += a[i];
    }
    int min_time = sum + (n-1)*10;
    if(min_time > d) {
        cout << -1 << endl;
        return 0;
    }
    int rem = d - sum;
    int jokes_between = (n-1) * 2;
    int more_jokes = (rem - (n-1)*10)/5;
    cout << jokes_between + more_jokes << endl;
    return 0;
}