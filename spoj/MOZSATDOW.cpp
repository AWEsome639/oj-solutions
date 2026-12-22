#include <bits/stdc++.h>
using namespace std;
int main() {
    long long X;
    cin >> X;
    string days[] = {"Friday", "Saturday", "Sunday", "Monday", "Tuesday", "Wednesday", "Thursday"};
    cout << days[X % 7] << endl;
    return 0;
}