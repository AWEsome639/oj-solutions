#include <bits/stdc++.h>
using namespace std;

typedef unsigned int u32;
typedef unsigned long long u64;
static const u32 BASE = 1000000000u;

/* convert digit string (chars '0'..'9') interpreted in base b into big decimal number */
vector<u32> fromBaseDigits(const string &s, int b){
    vector<u32> v(1,0); /* little endian, base 1e9 */
    for(size_t i=0;i<s.size();++i){
        int d = s[i]-'0';
        u64 carry = (u64)d;
        for(size_t j=0;j<v.size();++j){
            u64 cur = (u64)v[j]*(u64)b + carry;
            v[j] = (u32)(cur % BASE);
            carry = cur / BASE;
        }
        while(carry){ v.push_back((u32)(carry % BASE)); carry /= BASE; }
    }
    return v;
}

vector<u32> bigAdd(const vector<u32> &a, const vector<u32> &b){
    vector<u32> r; r.reserve(max(a.size(),b.size())+1);
    u64 carry = 0;
    for(size_t i=0;i<max(a.size(),b.size());++i){
        u64 cur = carry;
        if(i<a.size()) cur += a[i];
        if(i<b.size()) cur += b[i];
        r.push_back((u32)(cur % BASE));
        carry = cur / BASE;
    }
    if(carry) r.push_back((u32)carry);
    return r;
}

/* write big number in base b, digits most significant first, no leading zeros (0 -> "0") */
vector<int> toBase(const vector<u32> &a, int b){
    if(a.size()==1 && a[0]==0) return vector<int>(1,0);
    vector<u32> cur = a;
    vector<int> digs;
    while(!(cur.size()==1 && cur[0]==0)){
        u64 rem = 0;
        for(size_t i=cur.size(); i-->0; ){
            u64 cur2 = rem*BASE + cur[i];
            cur[i] = (u32)(cur2 / (u64)b);
            rem = cur2 % (u64)b;
        }
        digs.push_back((int)rem);
        while(cur.size()>1 && cur.back()==0) cur.pop_back();
    }
    reverse(digs.begin(), digs.end());
    return digs;
}

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    while(T--){
        char sx[256], sy[256];
        int b1, b2;
        if(scanf("%255s %255s %d %d", sx, sy, &b1, &b2)!=4) break;
        vector<u32> X = fromBaseDigits(string(sx), b1);
        vector<u32> Y = fromBaseDigits(string(sy), b1);
        vector<int> z1 = toBase(bigAdd(X,Y), b1);

        X = fromBaseDigits(string(sx), b2);
        Y = fromBaseDigits(string(sy), b2);
        vector<int> z2 = toBase(bigAdd(X,Y), b2);

        printf("%s\n", (z1==z2) ? "yes" : "no");
    }
    return 0;
}
