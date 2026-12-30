#include <cstdio>
#include <vector>
using namespace std;
typedef unsigned long long u64;
static vector<u64> mulSmall(const vector<u64>& a, u64 m){
    vector<u64> r(a.size()+1,0); u64 carry=0; const u64 B=1000000000ULL;
    for(size_t i=0;i<a.size();i++){ u64 cur=a[i]*m+carry; r[i]=cur%B; carry=cur/B; }
    size_t n=a.size(); r[n]=carry;
    while(!r.empty() && r.back()==0) r.pop_back();
    return r;
}
static void divSmall(vector<u64>& a, u64 d){
    const u64 B=1000000000ULL; u64 rem=0;
    for(size_t i=a.size(); i-- >0; ){ u64 cur=a[i]+rem*B; a[i]=cur/d; rem=cur%d; }
    while(!a.empty() && a.back()==0) a.pop_back();
}
int main(){
    int n;
    while(scanf("%d",&n)==1 && n!=0){
        vector<u64> c; c.push_back(1);       /* C_0 = 1 */
        for(int k=1;k<=n;k++){
            /* C_k = C_{k-1} * (4k-2) / (k+1) */
            c = mulSmall(c, (u64)(4*k-2));
            divSmall(c, (u64)(k+1));
        }
        /* answer modulo 1,000,000; base 1e9 is a multiple of 1e6 */
        unsigned long long low = c.empty()? 0ULL : (c[0] % 1000000ULL);
        printf("%llu\n", low);
    }
    return 0;
}
