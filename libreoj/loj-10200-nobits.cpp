#include <cstdio>
#include <cstring>
#include <cmath>
#include <vector>
#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    const int LIM = 1000000;
    vector<char> isp(LIM + 1, 1);
    isp[0] = isp[1] = 0;
    for (int i = 2; (long long)i * i <= LIM; ++i)
        if (isp[i])
            for (long long j = (long long)i * i; j <= LIM; j += i) isp[(int)j] = 0;

    int n;
    while (cin >> n && n != 0) {
        int a = -1, b = -1;
        for (int x = 3; x * 2 <= n; x += 2) {
            if (isp[x] && isp[n - x]) { a = x; b = n - x; break; }
        }
        if (a == -1)
            cout << "Goldbach's conjecture is wrong.\n";
        else
            cout << n << " = " << a << " + " << b << "\n";
    }
    return 0;
}
