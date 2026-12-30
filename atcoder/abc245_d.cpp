#include <cstdio>
#include <vector>
using namespace std;
int main(){int n,m;if(scanf("%d %d",&n,&m)!=2)return 0;
vector<long long>A(n+1),C(n+m+1);
for(int i=0;i<=n;i++)scanf("%lld",&A[i]);
for(int i=0;i<=n+m;i++)scanf("%lld",&C[i]);
vector<long long>B(m+1,0);
B[m]=C[n+m]/A[n];
for(int j=m-1;j>=0;j--){
  long long s=C[n+j];
  for(int i=0;i<=n-1;i++){
    int k=n+j-i;
    if(k<0||k>m)continue;
    s-=A[i]*B[k];
  }
  B[j]=s/A[n];
}
for(int i=0;i<=m;i++){if(i)printf(" ");printf("%lld",B[i]);}
printf("\n");
return 0;}
