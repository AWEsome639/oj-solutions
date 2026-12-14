#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll gcd(ll a, ll b) { while (b) { ll t = a % b; a = b; b = t; } return a; }

void exgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) { x = 1; y = 0; return; }
    exgcd(b, a % b, y, x);
    y -= a / b * x;
}

int main() {
    int n;
    ll a, b;
    if (scanf("%d %lld %lld", &n, &a, &b) != 3) return 0;
    vector<ll> h(n + 2);
    for (int i = 1; i <= n; i++) scanf("%lld", &h[i]);

    ll g = gcd(a, b);
    ll A = a / g, B = b / g;

    vector<ll> d(n + 2);
    d[1] = h[1];
    for (int i = 2; i <= n; i++) d[i] = h[i] - h[i - 1];
    d[n + 1] = -h[n];

    for (int i = 1; i <= n + 1; i++) {
        if (d[i] % g != 0) { printf("-1\n"); return 0; }
        d[i] /= g;
    }

    vector<ll> X(n + 2), Y(n + 2);
    ll u, v;
    exgcd(A, B, u, v);
    ll sumX = 0;
    for (int i = 1; i <= n + 1; i++) {
        ll x = u * d[i];
        ll y = v * d[i];
        ll t = x % B;
        if (t < 0) t += B;
        ll k = (t - x) / B;
        x = t;
        y = y - A * k;
        X[i] = x;
        Y[i] = y;
        sumX += x;
    }

    auto absll = [](ll z) { return z < 0 ? -z : z; };
    ll total = 0;
    for (int i = 1; i <= n + 1; i++) total += absll(X[i]) + absll(Y[i]);

    if (sumX != 0) {
        int dir = sumX > 0 ? -1 : 1; /* -1: lower x, +1: raise x */
        ll need = absll(sumX) / B;
        priority_queue<pair<ll, int>, vector<pair<ll, int> >, greater<pair<ll, int> > > pq;
        for (int i = 1; i <= n + 1; i++) {
            if (X[i] == 0 && Y[i] == 0) continue;
            ll nx = X[i] + dir * B;
            ll ny = Y[i] - dir * A;
            ll delta = absll(nx) + absll(ny) - absll(X[i]) - absll(Y[i]);
            pq.push(make_pair(delta, i));
        }
        for (ll step = 0; step < need; step++) {
            pair<ll, int> top = pq.top(); pq.pop();
            int i = top.second;
            total += top.first;
            X[i] += dir * B;
            Y[i] -= dir * A;
            ll nx = X[i] + dir * B;
            ll ny = Y[i] - dir * A;
            ll delta = absll(nx) + absll(ny) - absll(X[i]) - absll(Y[i]);
            pq.push(make_pair(delta, i));
        }
    }

    printf("%lld\n", total / 2);
    return 0;
}
