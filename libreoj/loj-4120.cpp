#include <bits/stdc++.h>
using namespace std;
enum Status { FREE, IN_USE, BLOCKED };

struct Trie {
  int depth;
  Trie* children[2];
  Status status;
  int needToAssign;
  Trie(int d): depth(d), status(FREE), needToAssign(0) { children[0]=children[1]=nullptr; }
  Trie* get(int bit){
    if(!children[bit]) children[bit]=new Trie(depth+1);
    return children[bit];
  }
};

int main(){
  ios::sync_with_stdio(false); cin.tie(nullptr);
  int n; cin>>n;
  Trie root(0);
  vector<Trie*> need;
  for(int i=0;i<n;i++){
    string s; cin>>s;
    Trie* node=&root;
    for(char ch:s){
      int bit=ch-'0';
      node->status=BLOCKED;
      node=node->get(bit);
    }
    if(node->needToAssign==0) need.push_back(node);
    node->needToAssign++;
  }
  sort(need.begin(),need.end(),[](Trie*a,Trie*b){ return a->depth>b->depth; });
  long long answer=0;
  for(Trie* source: need){
    queue<Trie*> q, expandable;
    q.push(source);
    while(source->needToAssign>0){
      if(!expandable.empty() && (q.empty() || expandable.front()->depth+2<=q.front()->depth)){
        Trie* node=expandable.front(); expandable.pop();
        source->needToAssign--;
        node->status=BLOCKED;
        answer += node->depth - source->depth + 2;
        for(int bit=0;bit<=1;bit++){
          node->get(bit)->status=IN_USE;
          expandable.push(node->get(bit));
        }
      } else {
        Trie* node=q.front(); q.pop();
        if(node->status==FREE){
          source->needToAssign--;
          node->status=IN_USE;
          answer += node->depth - source->depth;
        }
        if(node->status==BLOCKED){
          for(int bit=0;bit<=1;bit++) q.push(node->get(bit));
        } else {
          expandable.push(node);
        }
      }
    }
  }
  cout<<answer<<"\n";
}
// Time: O(sum length), Memory: O(sum length)
