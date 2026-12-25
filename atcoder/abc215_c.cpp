#include <bits/stdc++.h>
using namespace std;

// Function to compute factorials up to n
vector<long long> compute_factorials(int n) {
    vector<long long> fact(n+1, 1);
    for(int i=1; i<=n; ++i) fact[i] = fact[i-1]*i;
    return fact;
}

// Function to count number of permutations given character counts
long long count_perms(const vector<int>& cnt, const vector<long long>& fact, int total) {
    long long res = fact[total];
    for(int c : cnt) res /= fact[c];
    return res;
}

int main() {
    string S;
    long long K;
    cin >> S >> K;
    int N = S.size();
    vector<long long> fact = compute_factorials(N);
    vector<int> cnt(26, 0);
    for(char c : S) cnt[c-'a']++;

    string ans;
    for(int pos = 0; pos < N; ++pos) {
        for(int i = 0; i < 26; ++i) {
            if(cnt[i] == 0) continue;
            cnt[i]--;
            long long num = count_perms(cnt, fact, N-pos-1);
            if(K > num) {
                K -= num;
                cnt[i]++;
            } else {
                ans += (char)('a'+i);
                break;
            }
        }
    }
    cout << ans << endl;
    return 0;
}
