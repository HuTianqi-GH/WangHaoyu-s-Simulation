#include <bits/stdc++.h>
using namespace std;
const int N=605, INF=1000000007;
static int d[N][N], a[N];
static long long best[N][N];
int main(){
 freopen("distance.in","r",stdin); freopen("distance.out","w",stdout);
 int n,m; if(scanf("%d%d",&n,&m)!=2) return 0;
 for(int i=0;i<n;i++) scanf("%d",&a[i]);
 for(int i=0;i<n;i++) for(int j=0;j<n;j++) d[i][j]=i==j?0:INF, best[i][j]=i==j?0:LLONG_MAX/4;
 while(m--){int u,v,w; scanf("%d%d%d",&u,&v,&w); --u;--v; d[u][v]=w; best[u][v]=1LL*max(a[u],a[v])*w;}
 vector<int> ord(n); iota(ord.begin(),ord.end(),0); sort(ord.begin(),ord.end(),[](int x,int y){return a[x]<a[y];});
 for(int k:ord) for(int i=0;i<n;i++) {int dik=d[i][k]; if(dik==INF) continue; for(int j=0;j<n;j++) {int nd=max(dik,d[k][j]); if(nd<d[i][j]) {d[i][j]=nd; long long v=1LL*nd*max({a[i],a[j],a[k]}); if(v<best[i][j]) best[i][j]=v;}}}
 long long ans=0; for(int i=0;i<n;i++) for(int j=0;j<n;j++) ans+=best[i][j]; printf("%lld\n",ans);
}
