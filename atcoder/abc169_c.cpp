#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read input
    long long A;
    string B_str;
    cin >> A >> B_str;

    // Parse B_str to get B as integer (B * 100)
    int dot_pos = B_str.find('.');
    int B100 = 0;
    if (dot_pos == string::npos) {
        // No decimal point, e.g., "2"
        B100 = stoi(B_str) * 100;
    } else {
        // Has decimal point
        string int_part = B_str.substr(0, dot_pos);
        string frac_part = B_str.substr(dot_pos + 1);
        // Pad frac_part to 2 digits
        while (frac_part.size() < 2) frac_part += '0';
        if (frac_part.size() > 2) frac_part = frac_part.substr(0, 2);
        B100 = stoi(int_part) * 100 + stoi(frac_part);
    }

    // Compute (A * B100) / 100, truncating fractional part
    long long result = (A * B100) / 100;

    // Output result
    cout << result << endl;
    return 0;
}
