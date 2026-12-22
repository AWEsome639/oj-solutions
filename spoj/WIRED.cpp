#include <bits/stdc++.h>
using namespace std;
int main(){int T;if(scanf("%d",&T)!=1)return 0;while(T--){int L[4],R[4];for(int i=0;i<4;i++)scanf("%d",&L[i]);for(int i=0;i<4;i++)scanf("%d",&R[i]);for(int i=0;i<4;i++){int pos=-1;for(int j=0;j<4;j++)if(R[j]==L[i]){pos=j;break;}if(i)putchar(' ');printf("%d",pos+1);}putchar('\n');}return 0;}
