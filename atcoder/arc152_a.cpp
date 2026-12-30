#include <cstdio>
#include <vector>
int main(){int N;long long L;scanf("%d %lld",&N,&L);std::vector<int>a(N);for(int i=0;i<N;i++)scanf("%d",&a[i]);long long pre=0;for(int j=0;j<N;j++){if(a[j]==2&&(L-pre)<=(long long)j+1){printf("No\n");return 0;}pre+=a[j];}printf("Yes\n");return 0;}
