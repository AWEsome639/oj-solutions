#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct BIT{int n;vector<int> t;BIT(int n):n(n),t(n+2,0){}
 void add(int i,int v){for(i++;i<=n+1;i+=i&-i)t[i]+=v;}
 int sum(int i){int s=0;if(i<0)return 0;for(i++;i>0;i-=i&-i)s+=t[i];return s;} // sum of indices 0..i
};
int main(){int N,Q;if(scanf("%d %d",&N,&Q)!=2)return 0;BIT colbit(Q+2),rowbit(Q+2);
 vector<int> tr(N+1,0),tc(N+1,0);
 colbit.add(0,N);
 ll total=0;string out;out.reserve((size_t)Q*12);
 for(int t=1;t<=Q;t++){int typ,x;scanf("%d %d",&typ,&x);
   if(typ==1){int old=tr[x];
     ll newc=colbit.sum(t-1);
     ll oldc=old>0?colbit.sum(old-1):0;
     total+=newc-oldc;
     if(old>0)rowbit.add(old,-1);
     rowbit.add(t,1);tr[x]=t;
   }else{int oldc=tc[x];
     int rowsgt=rowbit.sum(Q+1)-rowbit.sum(oldc); // rows with t_row>oldc
     total-=rowsgt;
     colbit.add(oldc,-1);colbit.add(t,1);tc[x]=t;
   }
   out+=to_string(total);out+='\n';
 }
 fputs(out.c_str(),stdout);return 0;}
