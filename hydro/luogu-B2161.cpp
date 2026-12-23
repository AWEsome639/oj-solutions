#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    if (n == 0) {
        cout << 0 << endl;
        return 0;
    }
    string binary = "";
    while (n > 0) {
        binary += (n % 2) + '0'; // Append the remainder as a character
        n /= 2; // Divide n by 2
    }
    reverse(binary.begin(), binary.end()); // Reverse the string to get the correct binary representation
    cout << binary << endl;
    return 0;
}
