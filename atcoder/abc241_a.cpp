#include <bits/stdc++.h>
using namespace std;

// main function
int main() {
    // array to store a_0 to a_9
    int a[10];
    for(int i = 0; i < 10; ++i) {
        cin >> a[i];
    }
    // start from 0
    int x = 0;
    // press the button 3 times
    for(int i = 0; i < 3; ++i) {
        x = a[x];
    }
    // output the result
    cout << x << endl;
    return 0;
}
