#include <bits/stdc++.h>
using namespace std;

// Max N is 1e15, so max Fibonacci index needed is about 80
const int MAXK = 76;

// f[k]: Fibonacci numbers, f[0]=1, f[1]=1, f[2]=2, ...
vector<long long> f;

// T[k]: total number of '1's among all Zeckendorf representations of length k (k>=1)
// PrefixT[k]: sum_{i=1}^k T[i]
vector<long long> T, PrefixT;

// PrefixLen[k]: sum_{i=1}^k i*f[i-1], total digits in all Zeckendorf representations of length <=k
vector<long long> PrefixLen;

// Precompute Fibonacci numbers and helper arrays
void precompute() {
    f.assign(MAXK+2, 0);
    f[0] = 1;
    f[1] = 1;
    for (int i = 2; i <= MAXK+1; ++i) {
        f[i] = f[i-1] + f[i-2];
    }
    T.assign(MAXK+2, 0);
    PrefixT.assign(MAXK+2, 0);
    PrefixLen.assign(MAXK+2, 0);

    // T[1]=1, T[2]=1
    T[1] = 1;
    T[2] = 1;
    PrefixT[1] = T[1];
    PrefixT[2] = T[1] + T[2];
    PrefixLen[1] = 1 * f[0];
    PrefixLen[2] = PrefixLen[1] + 2 * f[1];
    for (int k = 3; k <= MAXK; ++k) {
        // T[k] = f[k-1] + Z(f[k-1]-1)
        // We'll compute Z(f[k-1]-1) recursively below
        // For now, set T[k]=0, fill later
        T[k] = -1;
    }
    // Now fill T[k] for k>=3 using Z(M)
    // We'll use a memoized Z(M)
    unordered_map<long long, long long> Zmemo;
    function<long long(long long)> Z = [&](long long M) -> long long {
        if (M <= 0) return 0;
        if (Zmemo.count(M)) return Zmemo[M];
        // Find largest K with f[K] <= M
        int K = upper_bound(f.begin(), f.end(), M) - f.begin() - 1;
        long long V = M - f[K];
        long long res = PrefixT[K-1] + (V+1) + Z(V);
        Zmemo[M] = res;
        return res;
    };
    for (int k = 3; k <= MAXK; ++k) {
        T[k] = f[k-1] + Z(f[k-1]-1);
        PrefixT[k] = PrefixT[k-1] + T[k];
        PrefixLen[k] = PrefixLen[k-1] + k * f[k-1];
    }
}

// Z(M): total number of '1's in Zeckendorf representations of 1..M
unordered_map<long long, long long> Zmemo;
long long Z(long long M) {
    if (M <= 0) return 0;
    if (Zmemo.count(M)) return Zmemo[M];
    // Find largest K with f[K] <= M
    int K = upper_bound(f.begin(), f.end(), M) - f.begin() - 1;
    long long V = M - f[K];
    long long res = PrefixT[K-1] + (V+1) + Z(V);
    Zmemo[M] = res;
    return res;
}

// D(M): total digits in Zeckendorf representations of 1..M
long long D(long long M) {
    if (M <= 0) return 0;
    int K = upper_bound(f.begin(), f.end(), M) - f.begin() - 1;
    long long res = PrefixLen[K-1] + K * (M - f[K] + 1);
    return res;
}

// Get Zeckendorf representation of M as vector<int> (MSB first)
vector<int> get_zeckendorf_digits(long long M) {
    vector<int> digits;
    int K = upper_bound(f.begin(), f.end(), M) - f.begin() - 1;
    long long rem = M;
    bool skip = false;
    for (int k = K; k >= 1; --k) {
        if (skip) {
            digits.push_back(0);
            skip = false;
            continue;
        }
        if (f[k] <= rem) {
            digits.push_back(1);
            rem -= f[k];
            skip = true; // skip next lower weight (no adjacent 1s)
        } else {
            digits.push_back(0);
        }
    }
    return digits;
}

int main() {
    precompute();
    long long N;
    cin >> N;
    if (N == 0) {
        cout << 0 << endl;
        return 0;
    }
    // Binary search minimal M with D(M) >= N
    long long lo = 1, hi = N, ansM = 1;
    while (lo <= hi) {
        long long mid = lo + (hi - lo) / 2;
        long long d = D(mid);
        if (d >= N) {
            ansM = mid;
            hi = mid - 1;
        } else {
            lo = mid + 1;
        }
    }
    long long total_digits_before = D(ansM - 1);
    long long extra = N - total_digits_before;
    long long ones_before = Z(ansM - 1);
    // Get Zeckendorf digits of ansM
    vector<int> digits = get_zeckendorf_digits(ansM);
    long long ones_in_extra = 0;
    for (int i = 0; i < (long long)digits.size() && i < extra; ++i) {
        if (digits[i] == 1) ++ones_in_extra;
    }
    cout << ones_before + ones_in_extra << endl;
    return 0;
}
