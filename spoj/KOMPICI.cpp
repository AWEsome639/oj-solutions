#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    if(scanf("%d",&N)!=1) return 0;
    static long long freq[1024], sub[1024];
    char s[64];
    for(int i=0;i<N;i++){
        scanf("%s",s);
        int mask=0;
        for(char *p=s;*p;p++) mask |= 1<<(*p-'0');
        freq[mask]++;
    }
    for(int m=0;m<1024;m++) sub[m]=freq[m];
    for(int b=0;b<10;b++)
        for(int m=0;m<1024;m++)
            if(m&(1<<b)) sub[m]+=sub[m^(1<<b)];
    long long ordered=0;
    for(int m=0;m<1024;m++) if(freq[m]) ordered += freq[m]*sub[1023^m];
    long long total=(long long)N*(N-1)/2;
    long long disjoint=ordered/2;
    printf("%lld\n", total-disjoint);
    return 0;
}
