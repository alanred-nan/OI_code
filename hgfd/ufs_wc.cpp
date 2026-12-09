#include <bits/stdc++.h>
using namespace std;
int fa[100007];
int find(int x){
    if(fa[x]!=x){
        return fa[x]=find(fa[x]);
    }
    return fa[x];
}
void unite(int x,int y){
    x=find(x);
    y=find(y);
    if(x!=y){
        fa[x]=y;
    }
}
int main(){
    int n,m,ans=0;
    cin >> n >> m;
    for(int i=1;i<=2*n;i++){
        fa[i]=i;
    }
    for(int i=1;i<=m;i++){
        char ord;
        int a,b;
        cin >> ord >> a >> b;
        if(ord=='F'){
            unite(a,b);
            //unite(a+n,b+n); 为什么要注释掉
        }else{
            unite(b+n,a);
            unite(a+n,b);
        }
    }
    for(int i=1;i<=n;i++){
        if(fa[i]==i){
            ans++;
        }
    }
    cout << ans;
}