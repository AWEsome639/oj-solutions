#include <bits/stdc++.h>
using namespace std;
typedef unsigned int u32;
typedef vector<u32> Big; // little endian, base 1e9
static const u32 BASE = 1000000000u;
static void trim(Big &a){ while(a.size()>1 && a.back()==0) a.pop_back(); }
static Big fromSmall(unsigned long long v){ Big a; a.push_back((u32)(v%BASE)); v/=BASE; while(v){ a.push_back((u32)(v%BASE)); v/=BASE; } return a; }
static Big addBig(const Big &a, const Big &b){
    Big r(max(a.size(), b.size())+1, 0);
    u32 carry=0;
    for(size_t i=0;i<r.size();i++){
        unsigned long long s = carry;
        if(i<a.size()) s+=a[i];
        if(i<b.size()) s+=b[i];
        r[i]=(u32)(s%BASE); carry=(u32)(s/BASE);
    }
    trim(r); return r;
}
static Big mulSmall(const Big &a, u32 k){
    if(k==0) return fromSmall(0);
    Big r(a.size()+1, 0);
    unsigned long long carry=0;
    for(size_t i=0;i<a.size();i++){
        unsigned long long s=(unsigned long long)a[i]*k+carry;
        r[i]=(u32)(s%BASE); carry=s/BASE;
    }
    size_t i=a.size();
    while(carry){ if(i>=r.size()) r.push_back(0); r[i]=(u32)(carry%BASE); carry/=BASE; i++; }
    trim(r); return r;
}
static void printBig(const Big &a){
    printf("%u", a.back());
    for(int i=(int)a.size()-2;i>=0;i--) printf("%09u", a[i]);
    printf("\n");
}
int main(){
    long long L,M,T,N,Z;
    if(!(cin>>L>>M>>T>>N>>Z)) return 0;
    long long P = Z / T;
    Big mat = fromSmall((unsigned long long)M);
    Big imm = fromSmall((unsigned long long)(L - M));
    for(long long p=0;p<P;p++){
        Big births = mulSmall(mat, (u32)N);
        Big newMat = addBig(mat, imm);
        mat = newMat;
        imm = births;
    }
    Big total = addBig(mat, imm);
    printBig(total);
    return 0;
}
