#include <bits/stdc++.h>
using namespace std;

// Map for Roman numeral to integer conversion
unordered_map<char, int> roman_to_int_map = {
    {'I', 1}, {'V', 5}, {'X', 10}, {'L', 50},
    {'C', 100}, {'D', 500}, {'M', 1000}
};

// Convert Roman numeral to integer
int roman_to_int(const string &roman) {
    int result = 0;
    int n = roman.size();
    for (int i = 0; i < n; ++i) {
        if (i + 1 < n && roman_to_int_map[roman[i]] < roman_to_int_map[roman[i + 1]]) {
            result -= roman_to_int_map[roman[i]];
        } else {
            result += roman_to_int_map[roman[i]];
        }
    }
    return result;
}

// Convert integer to Roman numeral
string int_to_roman(int num) {
    vector<pair<int, string>> value_to_roman = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
        {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
    };
    string result;
    for (const auto &pair : value_to_roman) {
        while (num >= pair.first) {
            result += pair.second;
            num -= pair.first;
        }
    }
    return result;
}

int main() {
    for (int t = 0; t < 5; ++t) {
        string a, b, op;
        cin >> a >> b >> op;

        int num1 = roman_to_int(a);
        int num2 = roman_to_int(b);
        int result = 0;

        if (op == "+") {
            result = num1 + num2;
        } else if (op == "-") {
            result = num1 - num2;
        } else if (op == "*") {
            result = num1 * num2;
        } else if (op == "/") {
            result = num1 / num2;
        } else if (op == "%") {
            result = num1 % num2;
        }

        cout << int_to_roman(result) << endl;
    }
    return 0;
}
