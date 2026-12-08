#include <cstdio>
#include <cstring>
using namespace std;
bool isPrime(long long x){
    if(x<2)return false;
    if(x%2==0)return x==2;
    for(long long d=3; d*d<=x; d+=2) if(x%d==0) return false;
    return true;
}
int main(){
    int a,b;
    if(scanf("%d %d",&a,&b)!=2)return 0;
    // 枚举回文：长度 len 的奇数位（偶数位回文>11 均被 11 整除）
    for(int len=1; len<=9; len++){
        if(len==3 && 11>=a && 11<=b) printf("11\n");
        if(len>1 && len%2==0) continue;
        int half=(len+1)/2;
        int lo=1, hi=1;
        for(int i=1;i<half;i++){ lo*=10; hi*=10; }
        hi=hi*10-1;
        for(int p=lo; p<=hi; p++){
            char s[16]; int sn=0;
            int pp=p, dig[16], dn=0;
            while(pp>0){ dig[dn++]=pp%10; pp/=10; }
            for(int i=dn-1;i>=0;i--) s[sn++]=char('0'+dig[i]);
            int lim = (len%2)? sn-2 : sn-1;
            for(int i=lim;i>=0;i--) s[sn++]=s[i];
            s[sn]=0;
            long long v=0;
            for(int i=0;i<sn;i++) v=v*10+(s[i]-'0');
            if(v<a||v>b) continue;
            if(isPrime(v)) printf("%lld\n", v);
        }
    }
    return 0;
}
