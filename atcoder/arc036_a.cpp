#include <cstdio>
#include <vector>
int main(){int N,K;scanf("%d %d",&N,&K);std::vector<int>t(N);for(int i=0;i<N;i++)scanf("%d",&t[i]);for(int i=2;i<N;i++){if(t[i-2]+t[i-1]+t[i]<K){printf("%d\n",i+1);return 0;}}printf("-1\n");return 0;}
