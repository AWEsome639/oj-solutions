#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    string s1, s2, s3;
    // read three words
    cin >> s1 >> s2 >> s3;
    // output the acronym in uppercase
    cout << (char)toupper(s1[0]) << (char)toupper(s2[0]) << (char)toupper(s3[0]) << endl;
    return 0;
}
