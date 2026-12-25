#include <bits/stdc++.h>
using namespace std;

// Function to count how many times n can be divided by 2
int count_div2(int n) {
    int cnt = 0;
    while (n % 2 == 0) {
        n /= 2;
        cnt++;
    }
    return cnt;
}

int main() {
    int N;
    cin >> N;
    int ans = 1;
    int max_cnt = 0;
    for (int i = 1; i <= N; ++i) {
        int cnt = count_div2(i);
        if (cnt > max_cnt) {
            max_cnt = cnt;
            ans = i;
        }
    }
    cout << ans << endl;
    return 0;
}
