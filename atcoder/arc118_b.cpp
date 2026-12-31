#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
int main(){
    int k; long long n,m; scanf("%d %lld %lld",&k,&n,&m);
    vector<long long> a(k), b(k);
    vector<pair<long double,int>> rem(k);
    long long sum=0;
    for(int i=0;i<k;i++){
        scanf("%lld",&a[i]);
        long long num=a[i]*m;
        b[i]=num/n;
        long long r=num%n;
        rem[i]={(long double)r/(long double)n, i};
        sum+=b[i];
    }
    long long need=m-sum;
    if(need>0){
        sort(rem.begin(),rem.end(), [](const pair<long double,int>&x, const pair<long double,int>&y){ return x.first>y.first; });
        for(long long t=0;t<need && t<k;t++) b[rem[t].second]++;
    }
    for(int i=0;i<k;i++) printf("%lld%c", b[i], i==k-1?'\n':' ');
    return 0;
}
