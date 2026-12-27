#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    int N;
    cin >> N;
    // Consume the newline after N
    string dummy;
    getline(cin, dummy);
    for (int i = 1; i <= N; ++i) {
        string line;
        getline(cin, line);
        // Find the first space to split M and word
        size_t pos = line.find(' ');
        int M = stoi(line.substr(0, pos));
        string word = line.substr(pos + 1);
        // Output dataset number
        cout << i << ' ';
        // Output word without the M-th character (1-based)
        for (int j = 0; j < (int)word.size(); ++j) {
            if (j != M - 1) {
                cout << word[j];
            }
        }
        cout << '\n';
    }
    return 0;
}
