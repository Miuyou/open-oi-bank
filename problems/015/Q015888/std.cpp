#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
const ll inf = 1LL << 60;
struct Offer
{
    ll cost = inf;
    int id = 0;
};
struct List
{
    Offer a[2];
    void add(Offer x)
    {
        if (x.cost < a[0].cost)
        {
            a[1] = a[0];
            a[0] = x;
        }
        else if (x.cost < a[1].cost)
            a[1] = x;
    }
};
List red[N], blue[N];
ll f[N], g[N];
int main()
{
    int n, q, m = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int a, b, p, c;
        cin >> a >> p >> b >> c;
        red[a].add({p, i});
        blue[b].add({c, i});
        m = max(m, max(a, b));
    }
    for (int d = 1; d <= m; ++d)
    {
        List x, y;
        for (int j = d; j <= m; j += d)
        {
            for (Offer u : red[j].a)
                x.add(u);
            for (Offer v : blue[j].a)
                y.add(v);
        }
        f[d] = inf;
        for (Offer u : x.a)
        {
            for (Offer v : y.a)
            {
                if (u.id != v.id)
                    f[d] = min(f[d], u.cost + v.cost);
            }
        }
    }
    g[m + 1] = inf;
    for (int i = m; i >= 1; --i)
        g[i] = min(f[i], g[i + 1]);
    while (q--)
    {
        ll h;
        cin >> h;
        int d = upper_bound(g + 1, g + m + 1, h) - g - 1;
        cout << d << " " << f[d] << "\n";
    }
}
