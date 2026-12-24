#include<bits/stdc++.h>
using namespace std;
typedef unsigned long long U;
typedef unsigned int I;
const U LIM=1ULL<<31;
vector<int> P; vector<U> C;
U pw(U a,U e,U m){U r=1;for(;e;e>>=1,a=a*a%m)if(e&1)r=r*a%m;return r;}
bool pr(I n){if(n<2)return 0;for(I p:{2,3,5,7,11,13,17,19,23}){if(n==p)return 1;if(n%p==0)return 0;}I d=n-1,s=0;for(;~d&1;d>>=1)s++;for(I a:{2,3,5,7}){U x=pw(a,d,n);if(x==1||x==n-1)continue;bool ok=0;for(I r=1;r<s;r++){x=x*x%n;if(x==n-1){ok=1;break;}}if(!ok)return 0;}return 1;}
U g(U a,U b){while(b){U t=a%b;a=b;b=t;}return a;}
void go(U M,U L,int last,int k){
	if(k>1){
		U X=M-1,t=X;vector<pair<U,int>> f;
		for(int p:P){if((U)p*p>t)break;if(t%p==0){int e=0;while(t%p==0)t/=p,e++;f.push_back({p,e});}}
		if(t>1)f.push_back({t,1});
		vector<U> D{1};
		for(auto&pe:f){int z=D.size();U w=1;for(int e=1;e<=pe.second;e++){w*=pe.first;for(int i=0;i<z;i++)D.push_back(D[i]*w);}}
		U mr=(LIM-1)/M;
		for(U d:D){U r=d+1;if(r<=(U)last||r>mr||!pr(r))continue;if((M*r-1)%L==0)C.push_back(M*r);}
	}
	for(int q:P){
		if(q<=last)continue;U u=q;if(M*u*u>=LIM)break;
		U nl=L/g(L,u-1)*(u-1);if(nl>=LIM)continue;
		U nM=M*u;if(g(nM,nl)>1)continue;
		go(nM,nl,q,k+1);
	}
}
int main(){
	for(int i=2;i<=46340;i++){bool ok=1;for(int p=2;p*p<=i;p++)if(i%p==0){ok=0;break;}if(ok)P.push_back(i);}
	for(int p:P){if((U)p*p*p>=LIM)break;go(p,p-1,p,1);}
	sort(C.begin(),C.end());
	long long a,b;
	while(scanf("%lld %lld",&a,&b)==2){if(!a&&!b)break;bool f=0;for(U x:C)if(x>=a&&x<=b)printf("%llu\n",x),f=1;if(!f)puts("none");}
}
