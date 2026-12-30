#include <cstdio>
#include <cstring>
typedef long long ll;
static int n;
static ll m[10][10];
static ll detMinor(int r){
    /* build L (n x n) then delete row/col r -> (n-1)x(n-1) */
    ll a[10][10]; int N=n-1; int ii=0;
    for(int i=0;i<n;i++){
        if(i==r) continue;
        int jj=0;
        for(int j=0;j<n;j++){
            if(j==r) continue;
            a[ii][jj]=m[i][j]; jj++;
        }
        ii++;
    }
    ll sign=1, prev=1;
    for(int k=0;k<N-1;k++){
        if(a[k][k]==0){
            int p=-1;
            for(int i=k+1;i<N;i++) if(a[i][k]!=0){ p=i; break; }
            if(p<0) return 0;
            for(int j=0;j<N;j++){ ll t=a[k][j]; a[k][j]=a[p][j]; a[p][j]=t; }
            sign=-sign;
        }
        for(int i=k+1;i<N;i++) for(int j=k+1;j<N;j++){
            a[i][j]=(a[i][j]*a[k][k]-a[i][k]*a[k][j])/prev;
        }
        prev=a[k][k];
    }
    return sign*a[N-1][N-1];
}
int main(){
    char line[32];
    while(true){
        if(scanf("%d",&n)!=1) break;
        if(n==0) break;
        memset(m,0,sizeof(m));
        for(int i=0;i<n;i++){
            scanf("%s",line);
            for(int j=0;j<n;j++){
                if(line[j]=='1' && i!=j){
                    /* edge i->j: contributes to Laplacian for arborescences rooted elsewhere */
                    m[j][j]+=1;   /* indegree of j */
                    m[j][i]-=1;
                }
            }
        }
        ll total=0;
        if(n==1) total = 1;
        else for(int r=0;r<n;r++) total += detMinor(r);
        printf("%lld\n", total);
    }
    return 0;
}
