#include <bits/stdc++.h>
using namespace std;

// Function to replace all '6' with '5' in a string
string replace6with5(const string& s) {
    string res = s;
    for (char& c : res) {
        if (c == '6') c = '5';
    }
    return res;
}

// Function to replace all '5' with '6' in a string
string replace5with6(const string& s) {
    string res = s;
    for (char& c : res) {
        if (c == '5') c = '6';
    }
    return res;
}

int main() {
    string a, b;
    cin >> a >> b;

    // Minimum sum: replace all '6' with '5'
    int minA = stoi(replace6with5(a));
    int minB = stoi(replace6with5(b));
    int minSum = minA + minB;

    // Maximum sum: replace all '5' with '6'
    int maxA = stoi(replace5with6(a));
    int maxB = stoi(replace5with6(b));
    int maxSum = maxA + maxB;

    cout << minSum << " " << maxSum << endl;
    return 0;
}
