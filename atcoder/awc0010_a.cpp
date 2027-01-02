#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; long long M; if(scanf("%d %lld",&N,&M)!=2) return 0;
    long long s=0;
    for(int i=0;i<N;i++){ long long a; scanf("%lld",&a); s+=a; }
    printf("%s\n", s>=M?"Yes":"No");
    return 0;
}
