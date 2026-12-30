#include <cstdio>
#include <queue>
#include <string>
#include <iostream>
#include <algorithm>
using namespace std;
int main(){
    int n; string s;
    if(!(cin>>n>>s)) return 0;
    priority_queue<pair<long long,int>, vector<pair<long long,int>>, greater<pair<long long,int>>> pq;
    for(int i=0;i<n;i++) pq.push({0,i});
    for(char c: s){
        if(pq.size()<2) break;
        auto a=pq.top(); pq.pop();
        auto b=pq.top(); pq.pop();
        if(c=='1'){ a.first++; pq.push(b); pq.push(a); }
        else { b.first++; pq.push(a); pq.push(b); }
    }
    vector<long long> v;
    while(!pq.empty() && v.size()<2){ v.push_back(pq.top().first); pq.pop(); }
    sort(v.begin(), v.end());
    printf("%lld %lld\n", v[0], v[1]);
    return 0;
}
