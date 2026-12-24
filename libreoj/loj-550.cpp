#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;

static i128 one_dim(long long total_points, long long side, long long repeat)
{
    long long half = total_points / 2;
    long long q = half / repeat;
    long long r = half % repeat;

    i128 low_sum = (i128)repeat * q * (q - 1) / 2 + (i128)r * q;
    i128 all_sum = (i128)repeat * side * (side - 1) / 2;
    if (total_points & 1LL) all_sum -= q;

    return all_sum - 2 * low_sum;
}

static void print_i128(i128 x)
{
    if (x == 0) {
        cout << 0;
        return;
    }

    string s;
    while (x > 0) {
        int digit = (int)(x % 10);
        s.push_back(char('0' + digit));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    while (T--) {
        long long n, m, k;
        cin >> n >> m >> k;
        (void)k;

        long long total_points = n * m;
        i128 answer = one_dim(total_points, n, m)
                    + one_dim(total_points, m, n);

        print_i128(answer);
        cout << '\n';
    }

    return 0;
}
