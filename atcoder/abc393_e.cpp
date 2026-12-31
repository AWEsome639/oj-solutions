#include <bits/stdc++.h>
using namespace std;
int freq[1000005], cntm[1000005], ansv[1000005], A[1200005];
int main(){
    int N,K; scanf("%d %d",&N,&K);
    int mx=0;
    for(int i=0;i<N;i++){scanf("%d",&A[i]); freq[A[i]]++; if(A[i]>mx) mx=A[i];}
    for(int g=1;g<=mx;g++){ int c=0; for(int m=g;m<=mx;m+=g) c+=freq[m]; cntm[g]=c; }
    for(int g=mx;g>=1;g--) if(cntm[g]>=K){ for(int m=g;m<=mx;m+=g) if(ansv[m]<g) ansv[m]=g; }
    for(int i=0;i<N;i++) printf("%d\n",ansv[A[i]]);
    return 0;
}
