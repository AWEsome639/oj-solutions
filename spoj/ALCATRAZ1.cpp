#include<bits/stdc++.h>
using namespace std;
int main() {
    int T;
    cin >> T;
    while(T--) {
        string N;
        cin >> N;
        int sum = 0;
        for(char c : N) sum += c - '0';
        cout << sum << endl;
    }
    return 0;
}