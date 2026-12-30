#include <cstdio>
#include <cstring>
#include <string>
#include <vector>
#include <algorithm>
using namespace std;
typedef vector<int> Big; /* little endian base 10 */
static void mulSmall(Big &a, long long c){
    if(c==0){ a.assign(1,0); return; }
    long long carry=0;
    for(size_t i=0;i<a.size();i++){
        long long v=(long long)a[i]*c+carry;
        a[i]=(int)(v%10); carry=v/10;
    }
    while(carry){ a.push_back((int)(carry%10)); carry/=10; }
}
static void addBig(Big &a, const Big &b){
    if(a.size()<b.size()) a.resize(b.size(),0);
    int carry=0;
    for(size_t i=0;i<a.size();i++){
        int v=a[i]+(i<b.size()?b[i]:0)+carry;
        a[i]=v%10; carry=v/10;
    }
    if(carry) a.push_back(carry);
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n; scanf("%d",&n);
        vector<string> w(n);
        for(int i=0;i<n;i++){ char buf[128]; scanf("%s",buf); w[i]=buf; }
        Big acc(1,0), fact(1,1);
        for(int i=n-1;i>=0;i--){
            long long c=0;
            for(int j=i+1;j<n;j++) if(w[j]<w[i]) c++;
            if(c){ Big term=fact; mulSmall(term,c); addBig(acc,term); }
            if(i>0) mulSmall(fact,(long long)(n-i));
        }
        addBig(acc,Big(1,1));
        string s;
        for(int i=(int)acc.size()-1;i>=0;i--) s.push_back('0'+acc[i]);
        printf("%s\n", s.c_str());
    }
    return 0;
}
