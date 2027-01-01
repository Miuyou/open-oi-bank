#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll n;
vector<pair<ll, int>> p;
vector<ll> a;
void dfs(int i, ll d)
{
    if (i == (int)p.size())
    {
        a.push_back(n + n * n / d);
        return;
    }
    auto [x, e] = p[i];
    for (int j = 0; j <= e; ++j)
    {
        dfs(i + 1, d);
        if (d > n / x)
            break;
        d *= x;
    }
}
int main()
{
    int q;
    cin >> n >> q;
    ll t = n;
    for (ll x = 2; x * x <= t; ++x)
        if (t % x == 0)
        {
            int e = 0;
            while (t % x == 0)
                t /= x, ++e;
            p.push_back({x, 2 * e});
        }
    if (t > 1)
        p.push_back({t, 2});
    dfs(0, 1);
    sort(a.begin(), a.end());
    while (q--)
    {
        ll u;
        scanf("%lld", &u);
        auto it = upper_bound(a.begin(), a.end(), u);
        if (it == a.begin())
            puts("0");
        else
        {
            ll y = *(it - 1);
            printf("%lld %lld %lld\n", (ll)(it - a.begin()), n + n * n / (y - n), y);
        }
    }
}
