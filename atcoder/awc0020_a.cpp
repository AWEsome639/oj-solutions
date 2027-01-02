#include <bits/stdc++.h>
using namespace std;
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    long long sum=0;
    for(int i=0;i<N;i++){ long long a; scanf("%lld",&a); sum+=a; }
    printf("%s\n", (sum%N==0)?"Yes":"No");
    return 0;
}
