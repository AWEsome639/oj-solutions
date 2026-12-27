#include <bits/stdc++.h>
using namespace std;

// Function to get grade string based on marks
string get_grade(int m) {
    if (m >= 80 && m <= 100) return "A+";
    if (m >= 75 && m <= 79)  return "A";
    if (m >= 70 && m <= 74)  return "A-";
    if (m >= 65 && m <= 69)  return "B+";
    if (m >= 60 && m <= 64)  return "B";
    if (m >= 55 && m <= 59)  return "B-";
    if (m >= 50 && m <= 54)  return "C";
    if (m >= 45 && m <= 49)  return "D";
    return "F";
}

int main() {
    int T;
    cin >> T;
    for (int i = 1; i <= T; ++i) {
        int M;
        cin >> M;
        cout << "Case " << i << ": " << get_grade(M) << '\n';
    }
    return 0;
}
