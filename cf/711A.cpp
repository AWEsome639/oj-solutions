#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<string> seats(n);
    for(int i = 0; i < n; ++i) {
        cin >> seats[i];
    }
    bool found = false;
    for(int i = 0; i < n; ++i) {
        if(!found) {
            if(seats[i][0] == 'O' && seats[i][1] == 'O') {
                seats[i][0] = seats[i][1] = '+';
                found = true;
            } else if(seats[i][3] == 'O' && seats[i][4] == 'O') {
                seats[i][3] = seats[i][4] = '+';
                found = true;
            }
        }
    }
    if(found) {
        cout << "YES" << endl;
        for(int i = 0; i < n; ++i) {
            cout << seats[i] << endl;
        }
    } else {
        cout << "NO" << endl;
    }
    return 0;
}