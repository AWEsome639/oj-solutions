#include <bits/stdc++.h>
using namespace std;

// Main function
int main() {
    // Read today's weather
    string S;
    cin >> S;

    // Determine tomorrow's weather
    if (S == "Sunny") {
        cout << "Cloudy" << endl;
    } else if (S == "Cloudy") {
        cout << "Rainy" << endl;
    } else if (S == "Rainy") {
        cout << "Sunny" << endl;
    }

    return 0;
}
