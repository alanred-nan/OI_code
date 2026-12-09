#include <bits/stdc++.h>
using namespace std;
long long mod=1e8+7,fac[10000007],inv[10000007];
long long qpow(long long x,long long y){
    long long ans=1;
    while(y){
        if(y&1){
            ans=ans%mod*x%mod;
        }
        y/=2;
        x=x%mod*1ll*x%mod;
    }
    return ans%mod;
}
long long C(long long x,long long y){
    if(x-y<0) return 0;
    return fac[x]%mod*inv[x-y]%mod*inv[y]%mod;
}
int main(){
    int t;
    cin >> t;
    fac[0]=1;
    inv[0]=1;
    for(int i=1;i<=1e6+5;i++){
        fac[i]=fac[i-1]%mod*i%mod;
        inv[i]=inv[i-1]%mod*qpow(i,mod-2)%mod;
    }
    while(t--){
        int n,m;
        cin >> n >> m;
        cout << C(n,m)%mod<<"\n";
    }

    return 0;
}