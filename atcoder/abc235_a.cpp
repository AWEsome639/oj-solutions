#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int abc;
    cin >> abc;
    // Extract digits
    int a = abc / 100;
    int b = (abc / 10) % 10;
    int c = abc % 10;
    // Compute bca and cab
    int bca = b * 100 + c * 10 + a;
    int cab = c * 100 + a * 10 + b;
    // Output the sum
    cout << abc + bca + cab << endl;
    return 0;
}
