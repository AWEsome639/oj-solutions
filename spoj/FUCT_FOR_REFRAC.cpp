#include <bits/stdc++.h>
using namespace std;
long long gcdll(long long a,long long b){if(a<0)a=-a;if(b<0)b=-b;while(b){long long t=a%b;a=b;b=t;}return a;}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long num, den;
        cin >> num >> den;
        if (den == 0) {
            cout << "the denominator can not be zero" << endl;
            continue;
        }
        long long g = gcdll(num, den);
        num /= g;
        den /= g;
        if (den < 0) {
            num = -num;
            den = -den;
        }
        if (den == 1) cout << num << endl;
        else cout << num << " " << den << endl;
    }
    return 0;
}