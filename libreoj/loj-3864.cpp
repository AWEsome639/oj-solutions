#include <bits/stdc++.h>
using namespace std;

const int LCM = 2520;
int Lmask[1024];
unordered_map<long long, unsigned long long> memo;

bool valid(int rem, int mask){ return rem % Lmask[mask] == 0; }

// fill `left` more digits (1..9) on top of current rem/mask
unsigned long long F(int left, int rem, int mask){
    if(left == 0) return valid(rem, mask) ? 1ULL : 0ULL;
    long long key = ((long long)left<<22) | ((long long)rem<<10) | mask;
    auto it = memo.find(key);
    if(it != memo.end()) return it->second;
    unsigned long long res = 0;
    for(int d=1;d<=9;d++){
        int nr = (rem*10 + d) % LCM;
        int nm = mask | (1<<d);
        res += F(left-1, nr, nm);
    }
    memo[key] = res;
    return res;
}

unsigned long long countUpTo(long long x){
    if(x <= 0) return 0;
    vector<int> d;
    while(x){ d.push_back(x%10); x/=10; }
    reverse(d.begin(), d.end());
    int L = d.size();
    unsigned long long ans = 0;
    // shorter lengths
    for(int l=1;l<L;l++) ans += F(l, 0, 0);
    // tight walk
    int rem=0, mask=0; bool ok=true;
    for(int p=0;p<L;p++){
        int lim = d[p];
        for(int q=1;q<lim;q++){
            int nr = (rem*10+q)%LCM;
            int nm = mask | (1<<q);
            ans += F(L-1-p, nr, nm);
        }
        if(lim == 0){ ok=false; break; }
        rem = (rem*10+lim)%LCM;
        mask |= (1<<lim);
    }
    if(ok && valid(rem,mask)) ans++;
    return ans;
}

int main(){
    for(int m=0;m<1024;m++){
        int l=1;
        for(int d=1;d<=9;d++) if(m>>d&1){
            int a=l, b=d; while(b){int t=a%b;a=b;b=t;} l=l/a*d;
        }
        Lmask[m]=l;
    }
    long long l,r; cin >> l >> r;
    cout << countUpTo(r) - countUpTo(l-1) << '\n';
    return 0;
}
// Time: O(len*2520*1024*9), Memory: O(state)
