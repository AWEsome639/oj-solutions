#include <bits/stdc++.h>
using namespace std;
int main(){
 const int LIM=1000000;
 vector<int> spf(LIM+1);
 for(int i=2;i<=LIM;i++) if(!spf[i]) for(long long j=i;j<=LIM;j+=i) if(!spf[j]) spf[j]=i;
 vector<int> good;
 for(int m=2;m<=LIM;m++){ int x=m,cnt=0,last=0; while(x>1){ int p=spf[x]; if(p!=last){cnt++;last=p;} while(x%p==0)x/=p; } if(cnt==2) good.push_back(m); }
 int Q; scanf("%d",&Q);
 while(Q--){ long long A; scanf("%lld",&A); long long s=(long long)sqrtl((long double)A); while((s+1)*(s+1)<=A) s++; while(s*s>A) s--;
   int idx=(int)(upper_bound(good.begin(),good.end(),(int)s)-good.begin())-1; long long m=good[idx]; printf("%lld\n", m*m); }
 return 0;
}
