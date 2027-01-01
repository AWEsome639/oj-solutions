#include <bits/stdc++.h>
using namespace std;
long long S[300005], A[300005];
int main(){
    int N; scanf("%d",&N);
    for(int i=0;i<N;i++) scanf("%lld",&S[i]);
    // A_{i+3} = A_i + (S[i+1]-S[i])
    // build three residue classes with base 0
    vector<long long> cls[3];
    long long d[300005];
    for(int i=0;i+1<N;i++) d[i]=S[i+1]-S[i];
    // cur[i] = A_{i+1} (1-based) values with A1=A2=A3=0
    // A_{i+3} = A_i + d[i-1]
    vector<long long> v(N+3,0);
    long long mn[3]={0,0,0};
    for(int i=1;i<=N+2;i++){
        if(i<=3) v[i]=0;
        else v[i]=v[i-3]+d[i-4];
    }
    for(int i=1;i<=N+2;i++) mn[(i-1)%3]=min(mn[(i-1)%3], v[i]);
    // shift: A_i = v[i] - mn[class] + c_class
    long long base = -mn[0]-mn[1]-mn[2];
    long long R = S[0]-base;  // c0+c1+c2 = R
    if(R<0){ printf("No\n"); return 0; }
    long long c[3]={R,0,0};
    for(int i=1;i<=N+2;i++) A[i]=v[i]-mn[(i-1)%3]+c[(i-1)%3];
    for(int i=0;i<N;i++){
        if(A[i+1]+A[i+2]+A[i+3]!=S[i]){ printf("No\n"); return 0; }
    }
    for(int i=1;i<=N+2;i++) if(A[i]<0){ printf("No\n"); return 0; }
    printf("Yes\n");
    for(int i=1;i<=N+2;i++) printf("%lld%c",A[i], i==N+2?'\n':' ');
    return 0;
}
