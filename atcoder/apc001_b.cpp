#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> a(N),b(N);
    for(int i=0;i<N;i++) scanf("%lld",&a[i]);
    for(int i=0;i<N;i++) scanf("%lld",&b[i]);
    long long pos=0, neg=0;
    for(int i=0;i<N;i++){
        long long e=b[i]-a[i];
        if(e>0) pos+=e/2;
        else if(e<0) neg+=-e;
    }
    printf("%s\n", pos>=neg?"Yes":"No");
    return 0;
}
