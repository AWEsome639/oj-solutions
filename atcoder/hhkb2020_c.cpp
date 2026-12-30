#include <iostream>
#include <vector>
using namespace std;
int main(){int n;cin>>n;vector<int> cnt(200005,0);int cur=0;for(int i=0;i<n;i++){int p;cin>>p;if(p<=200001)cnt[p]++;while(cnt[cur])cur++;cout<<cur<<endl;}}
