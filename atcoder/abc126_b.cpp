#include <bits/stdc++.h>
using namespace std;

// Check if a string of two digits is a valid month (01 to 12)
bool is_month(const string& s) {
    if (s.size() != 2) return false;
    int m = (s[0] - '0') * 10 + (s[1] - '0');
    return 1 <= m && m <= 12;
}

int main() {
    string S;
    cin >> S;
    string first = S.substr(0, 2);
    string second = S.substr(2, 2);

    bool first_is_month = is_month(first);
    bool second_is_month = is_month(second);

    if (first_is_month && second_is_month) {
        cout << "AMBIGUOUS" << endl;
    } else if (first_is_month) {
        cout << "MMYY" << endl;
    } else if (second_is_month) {
        cout << "YYMM" << endl;
    } else {
        cout << "NA" << endl;
    }
    return 0;
}
