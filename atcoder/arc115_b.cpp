#include <cstdio>
using namespace std;
long long c[505][505];
int main(){int n;if(scanf("%d",&n)!=1)return 0;for(int i=0;i<n;i++)for(int j=0;j<n;j++)scanf("%lld",&c[i][j]);long long amin=c[0][0];for(int i=0;i<n;i++)if(c[i][0]<amin)amin=c[i][0];long long A[505],B[505];for(int i=0;i<n;i++)A[i]=c[i][0]-amin;for(int j=0;j<n;j++)B[j]=c[0][j]-c[0][0]+amin;bool ok=true;for(int i=0;i<n&&ok;i++)for(int j=0;j<n;j++){if(A[i]+B[j]!=c[i][j]){ok=false;break;}}if(!ok){printf("No\n");return 0;}printf("Yes\n");for(int i=0;i<n;i++)printf(i?" %lld":"%lld",A[i]);printf("\n");for(int j=0;j<n;j++)printf(j?" %lld":"%lld",B[j]);printf("\n");return 0;}
