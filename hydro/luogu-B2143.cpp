#include <bits/stdc++.h>
using namespace std;

// Function to convert a decimal number to a given base using recursion
void convertToBase(int x, int base, string &result) {
    if (x == 0) return; // Base case: if x is 0, stop recursion
    int remainder = x % base; // Calculate the remainder
    convertToBase(x / base, base, result); // Recursive call with the quotient
    if (remainder < 10) {
        result += char('0' + remainder); // Append digits 0-9
    } else {
        result += char('A' + (remainder - 10)); // Append letters A-F for bases > 10
    }
}

int main() {
    int x, m;
    cin >> x >> m; // Read the decimal number and the base
    string result = "";
    convertToBase(x, m, result); // Perform the conversion
    cout << result << endl; // Output the result
    return 0;
}
