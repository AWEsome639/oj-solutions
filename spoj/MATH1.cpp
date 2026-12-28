#include <bits/stdc++.h>
using namespace std;

struct Median {
    static const int OFF = 2002;
    static const int SZ = 4005;
    int freq[SZ];
    int n;
    int m;
    int lcnt, rcnt;
    long long lsum, rsum;

    Median(){}
    template<class It>
    Median(It begin, It end) { build(begin,end); }

    template<class It>
    void build(It begin, It end){
        n = (int)(end - begin);
        memset(freq,0,sizeof(freq));
        for(It it=begin; it!=end; ++it) freq[*it + OFF]++;
        lcnt=0;
        rcnt=n - freq[-n + OFF];
        m=-n;
        while(rcnt > n/2){
            lcnt += freq[m + OFF];
            m++;
            rcnt -= freq[m + OFF];
        }
        lsum=0; rsum=0;
        for(int v=-n; v<m; v++) lsum += (long long)v * freq[v+OFF];
        for(int v=m+1; v<=n; v++) rsum += (long long)v * freq[v+OFF];
    }

    long long calc() const {
        long long lsum2 = lsum + (long long)(n/2 - lcnt) * m;
        long long rsum2 = rsum + (long long)(n/2 - rcnt) * m;
        return rsum2 - lsum2;
    }

    void inc(int x){
        freq[x + OFF]--;
        freq[x + 1 + OFF]++;
        if(x < m - 1){
            lsum++;
        } else if(x == m - 1){
            lcnt--;
            lsum -= x;
        } else if(x == m){
            rcnt++;
            rsum += x + 1;
        } else {
            rsum++;
        }
        while(rcnt > n/2){
            lcnt += freq[m + OFF];
            lsum += (long long)m * freq[m + OFF];
            m++;
            rcnt -= freq[m + OFF];
            rsum -= (long long)m * freq[m + OFF];
        }
    }
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T; if(!(cin>>T)) return 0;
    while(T--){
        int n; cin>>n;
        vector<int> x(n);
        int pref=0;
        for(int i=0;i<n;i++){
            int ai; cin>>ai;
            pref += ai;
            x[i] = pref - (i+1);
        }
        int S=pref;
        int iterations = n - S; // >=0
        Median med(x.begin(), x.end());
        for(int it=0; it<iterations; ++it){
            long long best = LLONG_MAX;
            int bestIndex = 0;
            for(int i=n-1; i>=0; --i){
                med.inc(x[i]);
                long long cur = med.calc();
                if(cur < best){ best=cur; bestIndex=i; }
            }
            for(int i=bestIndex; i<n; ++i) x[i]++;
            med.build(x.begin(), x.end());
        }
        cout << med.calc() << "\n";
    }
    return 0;
}
