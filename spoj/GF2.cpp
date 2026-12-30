#include <cstdio>
#include <vector>
#include <cstdint>
using namespace std;
typedef uint32_t u32; typedef uint64_t u64;
vector<u32> limbs;    /* little-endian base 2^32 */
static void addBit(size_t e, int sign){
    size_t pos=e/32; int b=(int)(e%32);
    while(limbs.size()<=pos) limbs.push_back(0);
    u64 add = (u64)1<<b;
    size_t i=pos;
    if(sign>0){
        u64 carry=add;
        while(carry){
            u64 cur=(u64)limbs[i]+carry;
            limbs[i]=(u32)cur; carry=cur>>32; i++;
            if(i>=limbs.size() && carry) limbs.push_back(0);
        }
    } else {
        long long sub=(long long)add;
        while(sub){
            long long cur=(long long)limbs[i]-sub;
            if(cur<0){ limbs[i]=(u32)(cur+(1LL<<32)); sub=1; }
            else { limbs[i]=(u32)cur; sub=0; }
            i++;
        }
    }
}
int main(){
    long long n; if(scanf("%lld",&n)!=1) return 0;
    /* factorize n */
    vector<long long> pf;
    long long m=n;
    for(long long p=2;p*p<=m;p++) if(m%p==0){ pf.push_back(p); while(m%p==0) m/=p; }
    if(m>1) pf.push_back(m);
    int w=(int)pf.size();
    for(int mask=0; mask<(1<<w); mask++){
        long long d=1; int bits=0;
        for(int i=0;i<w;i++) if(mask>>i&1){ d*=pf[i]; bits++; }
        int mu = (bits%2==0)? 1 : -1;
        addBit((size_t)(n/d), mu);
    }
    /* divide by n */
    u64 rem=0;
    for(size_t i=limbs.size(); i-->0; ){
        u64 cur = rem*( (u64)1<<32 ) + limbs[i];
        limbs[i] = (u32)(cur/(u64)n);
        rem = cur%(u64)n;
    }
    /* convert to decimal via repeated division by 1e9 */
    vector<u32> tens;
    bool zero=true;
    for(size_t i=0;i<limbs.size();i++) if(limbs[i]) zero=false;
    if(zero){ printf("0\n"); return 0; }
    while(true){
        u64 r=0;
        for(size_t i=limbs.size(); i-->0;){
            u64 cur = r*( (u64)1<<32 ) + limbs[i];
            limbs[i] = (u32)(cur/1000000000ULL);
            r = cur%1000000000ULL;
        }
        while(limbs.size()>1 && limbs.back()==0) limbs.pop_back();
        tens.push_back((u32)r);
        if(limbs.size()==1 && limbs[0]==0) break;
    }
    printf("%u",tens.back());
    for(size_t i=tens.size()-1; i-->0; ) printf("%09u",tens[i]);
    printf("\n");
    return 0;
}
