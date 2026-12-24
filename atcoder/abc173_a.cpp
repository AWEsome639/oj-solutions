#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    int N;
    cin >> N;
    // Calculate the minimum number of 1000-yen bills needed
    int bills = (N + 999) / 1000;
    // Calculate the total paid
    int paid = bills * 1000;
    // Output the change
    cout << paid - N << endl;
    return 0;
}
