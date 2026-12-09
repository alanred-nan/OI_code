#include <bits/stdc++.h>
using namespace std;
int fa[8000007];
long long mod=998244353;
vector<bool> v;
int find(int x){
    if(fa[x]==x) return x;
    else return fa[x]=find(fa[x]);
}
void unite(int x,int y){
    x=find(x);
    y=find(y);
    if(x!=y){
        fa[x]=y;
    }
}
int main(){
    ios::sync_with_stdio(0);
    cin.tie(0);
    int n,m;
    cin >> n >> m ;
    for(int i=1;i<=n;i++){
        fa[i]=i;
    }
    for(int i=1;i<=m;i++){
        int ord,x,y;
        cin >> ord >> x >> y;
        if(ord==0){
            unite(x,y);
        }else{
            v.push_back(find(x)==find(y));
        }
    }
    long long ans=0;
    //reverse(v.begin(),v.end());
    for(auto it:v){
        ans=((ans<<1)%mod+it)%mod;
    }
    cout << ans;
}