#include <bits/stdc++.h>
using namespace std;

// LEXI3: k-th next permutation cyclically, n<=250, k<n! (big decimal up to ~493 digits).
// Represent numbers in factoradic: digit e[j] has weight j! (0<=e[j]<=j).
// 1) Factoradic digits of k: repeatedly divmod decimal k by i=1..n-1.
// 2) Lehmer code of permutation: D[n-1-i] = count of unused values < p[i].
// 3) Add digits with carry, top overflow discarded (mod n!).
// 4) Unrank via Fenwick order statistics.

struct Fenwick {
    int n; vector<int> bit;
    Fenwick(int n=0):n(n),bit(n+1,0){}
    void add(int i,int v){ for(;i<=n;i+=i&-i) bit[i]+=v; }
    int sum(int i){ int s=0; for(;i>0;i-=i&-i) s+=bit[i]; return s; }
    int kth(int k){ // smallest index with prefix sum >= k
        int pos=0; int pw=1; while((pw<<1)<=n) pw<<=1;
        for(int d=pw; d; d>>=1){ int np=pos+d; if(np<=n && bit[np]<k){ pos=np; k-=bit[np]; } }
        return pos+1;
    }
};

// divide decimal string s by small d; return {quotient stripped, remainder}
pair<string,int> divmodStr(const string& s, int d) {
    string q; int rem=0;
    for(char ch : s){
        rem = rem*10 + (ch-'0');
        int dig = rem / d;
        rem %= d;
        if(!q.empty() || dig) q.push_back(char('0'+dig));
    }
    if(q.empty()) q = "0";
    return {q, rem};
}

int main(){
    int t;
    if(scanf("%d",&t)!=1) return 0;
    while(t--){
        int n;
        static char kbuf[4096];
        if(scanf("%d %4095s",&n,kbuf)!=2) return 0;
        vector<int> p(n);
        for(int i=0;i<n;i++) scanf("%d",&p[i]);
        string ks(kbuf);
        // factoradic digits of k: e[j] weight j!, j=0..n-1
        vector<int> e(n,0);
        for(int i=1;i<=n-1;i++){
            auto qr = divmodStr(ks, i+1); // e_i = k mod (i+1), k /= (i+1)
            e[i] = qr.second;
            ks = qr.first;
        }
        // Lehmer digits of permutation placed by weight j!
        vector<int> D(n,0);
        Fenwick fw(n);
        for(int i=1;i<=n;i++) fw.add(i,1);
        for(int i=0;i<n;i++){
            int c = fw.sum(p[i]-1);
            D[n-1-i] = c; // weight (n-1-i)!
            fw.add(p[i],-1);
        }
        // add e to D with carry
        int carry = 0;
        for(int j=0;j<n;j++){
            int sum = D[j] + e[j] + carry;
            int base = j+1;
            D[j] = sum % base;
            carry = sum / base; // at j=n-1, carry discarded (mod n!)
        }
        // unrank
        Fenwick fw2(n);
        for(int i=1;i<=n;i++) fw2.add(i,1);
        vector<int> ans(n);
        for(int pos=0;pos<n;pos++){
            int idx = D[n-1-pos]; // 0-based among remaining
            int val = fw2.kth(idx+1);
            ans[pos]=val;
            fw2.add(val,-1);
        }
        for(int i=0;i<n;i++){ if(i) putchar(' '); printf("%d",ans[i]); }
        putchar('\n');
    }
    return 0;
}
