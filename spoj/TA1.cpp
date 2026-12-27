#include <bits/stdc++.h>
using namespace std;

// Digital root function for a huge number given as string
int digital_root(const string& s) {
    int sum = 0;
    for(char c : s) {
        if(c >= '0' && c <= '9') {
            sum += c - '0';
        }
    }
    if(sum == 0) return 0;
    return (sum - 1) % 9 + 1;
}

int main() {
    int t;
    string line;
    getline(cin, line);
    t = stoi(line);
    for(int i = 0; i < t; ++i) {
        getline(cin, line);
        // Remove trailing spaces
        while(!line.empty() && isspace(line.back())) line.pop_back();
        cout << digital_root(line) << '\n';
    }
    return 0;
}
