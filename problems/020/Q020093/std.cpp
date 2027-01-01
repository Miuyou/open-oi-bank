#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int n, q;
    cin >> n >> q;
    vector<ll> a(n + 1);
    vector<pair<ll, int>> v;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        v.push_back({a[i], i});
    }
    sort(v.begin(), v.end());
    ll s = 1, b = 0;
    vector<function<pair<ll, int>()>> query(1);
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
            int i;
            cin >> i;
            ll c = s * a[i] + b;
            query.push_back([c, &s, &b, &v]()
                            {
                ll t=s*(c-b);
                int p=lower_bound(v.begin(),v.end(),make_pair(t,0))-v.begin();
                ll best=LLONG_MAX,x=0;
                int id=0;
                for(int j=max(0,p-1);j<=p&&j<(int)v.size();++j){
                    ll y=s*v[j].first+b,d=abs(y-c);
                    if(d<best||(d==best&&y<x)){
                        best=d;
                        x=y;
                        id=v[j].second;
                    }
                }
                return make_pair(best,id); });
        }
        else
        {
            int j;
            cin >> j;
            auto [d, id] = query[j]();
            cout << d << " " << id << "\n";
        }
    }
}
