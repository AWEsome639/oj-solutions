#include <bits/stdc++.h>
using namespace std;

unordered_map<string, int> wordVal = {
    {"zero",0},{"one",1},{"two",2},{"three",3},{"four",4},{"five",5},
    {"six",6},{"seven",7},{"eight",8},{"nine",9},{"ten",10},{"eleven",11},
    {"twelve",12},{"thirteen",13},{"fourteen",14},{"fifteen",15},{"sixteen",16},
    {"seventeen",17},{"eighteen",18},{"nineteen",19},{"twenty",20},{"thirty",30},
    {"forty",40},{"fifty",50},{"sixty",60},{"seventy",70},{"eighty",80},{"ninety",90},
    {"hundred",100},{"thousand",1000},{"million",1000000}
};

int parseNumber(const string& token) {
    int total = 0, cur = 0;
    stringstream ss(token);
    string part;
    while (getline(ss, part, '-')) {
        if (part == "and") continue;
        int v = wordVal[part];
        if (v == 100) {
            cur *= 100;
        } else if (v == 1000) {
            total += cur * 1000;
            cur = 0;
        } else if (v == 1000000) {
            total += cur * 1000000;
            cur = 0;
        } else {
            cur += v;
        }
    }
    return total + cur;
}

int reverseInt(int x) {
    int r = 0;
    while (x > 0) {
        r = r * 10 + x % 10;
        x /= 10;
    }
    return r;
}

int digitCount(int x) {
    if (x == 0) return 1;
    int c = 0;
    while (x > 0) {
        c++;
        x /= 10;
    }
    return c;
}

int simulate(int X) {
    int node = 0;
    int prev = -1;
    while (true) {
        int next;
        if (node == 0) {
            int Y = (X / 100) % 10;
            next = (Y <= 7) ? 7 : 9;
        } else if (node == 2) {
            int r = X % 3;
            if (r == 0) next = 7;
            else if (r == 1) next = 1;
            else next = 4;
        } else if (node == 4) {
            int Y = reverseInt(X);
            next = (Y > X) ? 6 : 2;
        } else if (node == 6) {
            int d = digitCount(X);
            next = (d % 2 == 0) ? 4 : 7;
        } else if (node == 7) {
            int r = (int)((1LL * X * X) % 7);
            if (r == 0) next = 2;
            else if (r == 1) next = 6;
            else if (r == 2) next = 8;
            else next = 0; // r == 4
        } else if (node == 8) {
            int r = X % 5;
            next = (r == 2 || r == 3) ? 7 : 9;
        } else if (node == 9) {
            next = (prev == 8) ? 0 : 8;
        } else {
            // node 1 should not happen here
            next = -1;
        }
        X--;
        if (X <= 0) return -1;
        prev = node;
        node = next;
        if (node == 1) return X;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string token;
    while (cin >> token) {
        int X = parseNumber(token);
        cout << simulate(X) << "\n";
    }
    return 0;
}
