#include <bits/stdc++.h>
int A[200005],ans[200005];
int main(){int N;if(scanf("%d",&N)!=1)return 0;for(int i=1;i<=N;i++)scanf("%d",&A[i]);
std::vector<int> st;
for(int d=1;d<=N;d++){while(!st.empty()&&A[st.back()]<A[d])st.pop_back();
 ans[d]=st.empty()?-1:st.back();st.push_back(d);}
for(int d=1;d<=N;d++)printf("%d%c",ans[d],d==N?'\n':' ');
return 0;}
