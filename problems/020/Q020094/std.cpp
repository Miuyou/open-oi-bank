#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n, q;
    cin >> n >> q;
    vector<ll> a(n + 1), x(n), sum(n + 1);
    vector<pair<ll, int>> v;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v.push_back({a[i], i});
    }
    sort(v.begin(), v.end());
    for (int i = 0; i < n; ++i)
    {
        x[i] = v[i].first;
        sum[i + 1] = sum[i] + x[i];
    }
    ll s = 1, b = 0;
    vector<function<pair<ll, int>(int)>> query(1);
    while (q--)
    {
        char op;
        cin >> op;
        if (op == 'T')
        {
            ll d;
            cin >> d;
            b += d;
        }
        else if (op == 'M')
        {
            s = -s;
            b = -b;
        }
        else if (op == 'S')
        {
            int i, j;
            cin >> i >> j;
            ll u = s * a[i] + b, w = s * a[j] + b;
            query.push_back([u, w, &s, &b, &x, &v, &sum](int k)
                            {
                ll l=s*(u-b),r=s*(w-b);
                if(l>r)swap(l,r);
                auto key=[&](int p){
                    return make_pair(max({0LL,l-x[p],x[p]-r}),s*x[p]+b);
                };
                int lo=0,hi=(int)x.size()-k;
                while(lo<hi){
                    int mid=(lo+hi)/2;
                    if(key(mid+k)<key(mid))lo=mid+1;
                    else hi=mid;
                }
                int a1=lo,a2=lo+k;
                int left=lower_bound(x.begin()+a1,x.begin()+a2,l)-x.begin();
                int right=upper_bound(x.begin()+a1,x.begin()+a2,r)-x.begin();
                ll ans=(left-a1)*l-(sum[left]-sum[a1]);
                ans+=sum[a2]-sum[right]-(a2-right)*r;
                int p=key(a1)>key(a2-1)?a1:a2-1;
                return make_pair(ans,v[p].second); });
        }
        else
        {
            int t, k;
            cin >> t >> k;
            auto [ans, id] = query[t](k);
            cout << ans << " " << id << "\n";
        }
    }
}
