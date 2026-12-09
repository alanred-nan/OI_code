#include <bits/stdc++.h>
using namespace std;
struct f{
    int val,w;
}a[1000007];
bool cmp(f x,f y){
    return x.w>y.w;
}
bool ocped[1000007];
int main(){
    int n,m,ans=0;
    cin >> m >> n;
    for(int i=1;i<=n;i++){
        cin >> a[i].val;
    }
    for(int i=1;i<=n;i++){
        cin >> a[i].w;
    }
    sort(a+1,a+1+n,cmp);
    for(int i=1;i<=n;i++){
        bool suc=0;
        for(int j=a[i].val;j>=1;j--){//倒序求出最优
            if(!ocped[j]){
                ocped[j]=1;
                suc=1;
                break;
            }
        }
        if(!suc){
            for(int j=n;j>=1;j--){//在最劣位置插入
                if(!ocped[j]){
                    ocped[j]=1;
                    break;
                }
            }
            ans+=a[i].w;
        }
    }
    cout << m-ans;
    return 0;
}