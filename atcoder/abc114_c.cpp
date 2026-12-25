#include <bits/stdc++.h>
using namespace std;

// Function to check if x contains all digits 3,5,7 at least once
bool is753(long long x) {
    bool has3 = false, has5 = false, has7 = false;
    while (x) {
        int d = x % 10;
        if (d == 3) has3 = true;
        else if (d == 5) has5 = true;
        else if (d == 7) has7 = true;
        x /= 10;
    }
    return has3 && has5 && has7;
}

int main() {
    long long N;
    cin >> N;
    queue<long long> q;
    // Start with 3, 5, 7
    q.push(3);
    q.push(5);
    q.push(7);
    int ans = 0;
    while (!q.empty()) {
        long long x = q.front(); q.pop();
        if (x > N) continue;
        if (is753(x)) ++ans;
        // Append 3, 5, 7 to the current number
        if (x * 10 + 3 <= N) q.push(x * 10 + 3);
        if (x * 10 + 5 <= N) q.push(x * 10 + 5);
        if (x * 10 + 7 <= N) q.push(x * 10 + 7);
    }
    cout << ans << endl;
    return 0;
}
