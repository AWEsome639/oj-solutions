#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    vector<int> p(N);
    int sum = 0;
    int mx = 0;
    for (int i = 0; i < N; ++i) {
        cin >> p[i];
        sum += p[i];
        if (p[i] > mx) mx = p[i];
    }
    // Subtract the full price of the most expensive item, add its half price
    sum = sum - mx + mx / 2;
    cout << sum << endl;
    return 0;
}
