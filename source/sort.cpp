#include <bits/stdc++.h>
using namespace std;
struct Seg {
 int n; vector<int> mx,lazy;
 Seg(int n):n(n),mx(4*n+4,-1000000000),lazy(4*n+4){}
 void apply(int p,int x){mx[p]+=x;lazy[p]+=x;}
 void push(int p){if(lazy[p]){apply(p*2,lazy[p]);apply(p*2+1,lazy[p]);lazy[p]=0;}}
 void add(int p,int l,int r,int ql,int qr,int x){if(ql>r||qr<l)return;if(ql<=l&&r<=qr){apply(p,x);return;}push(p);int m=(l+r)/2;add(p*2,l,m,ql,qr,x);add(p*2+1,m+1,r,ql,qr,x);mx[p]=max(mx[p*2],mx[p*2+1]);}
 void setv(int p,int l,int r,int pos,int v){if(l==r){mx[p]=v;lazy[p]=0;return;}push(p);int m=(l+r)/2;if(pos<=m)setv(p*2,l,m,pos,v);else setv(p*2+1,m+1,r,pos,v);mx[p]=max(mx[p*2],mx[p*2+1]);}
};
struct BIT{int n;vector<int>b;BIT(int n):n(n),b(n+1){} void add(int x,int v){for(;x<=n;x+=x&-x)b[x]+=v;}int sum(int x){int s=0;for(;x;x-=x&-x)s+=b[x];return s;}};
int main(){
 freopen("sort.in","r",stdin);freopen("sort.out","w",stdout);
 ios::sync_with_stdio(false);cin.tie(nullptr);
 int n,q;if(!(cin>>n>>q))return 0; vector<int>a(n+1),p(q),v(q);vector<pair<int,int>> keys;keys.reserve(n+q);
 for(int i=1;i<=n;i++){cin>>a[i];keys.emplace_back(a[i],i);} for(int j=0;j<q;j++){cin>>p[j]>>v[j];keys.emplace_back(v[j],p[j]);}
 sort(keys.begin(),keys.end());keys.erase(unique(keys.begin(),keys.end()),keys.end());int K=keys.size(); Seg seg(K);BIT bit(K);
 auto pos=[&](int val,int idx){return int(lower_bound(keys.begin(),keys.end(),make_pair(val,idx))-keys.begin())+1;};
 auto insert=[&](int idx){int x=pos(a[idx],idx);int rank=bit.sum(x)+1; if(x<K)seg.add(1,1,K,x+1,K,-1);seg.setv(1,1,K,x,idx-rank);bit.add(x,1);};
 auto erase=[&](int idx){int x=pos(a[idx],idx);seg.setv(1,1,K,x,-1000000000);bit.add(x,-1);if(x<K)seg.add(1,1,K,x+1,K,1);};
 for(int i=1;i<=n;i++)insert(i);
 for(int j=0;j<q;j++){erase(p[j]);a[p[j]]=v[j];insert(p[j]);cout<<seg.mx[1]<<'\n';}
}
