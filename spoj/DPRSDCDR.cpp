#include <bits/stdc++.h>
using namespace std;
int main(){int N;if(scanf("%d",&N)!=1)return 0;while(N--){int nCT,nLab,tCT,tLab,tCls;scanf("%d %d %d %d %d",&nCT,&nLab,&tCT,&tLab,&tCls);int spent=tCls+nCT*tCT+nLab*tLab;int free=24-10-spent;puts(free>=3?"Khushi":"Hotash");}return 0;}
