#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 200010;
struct Run
{
    ll x, d, k;
};
struct Record
{
    char tag;
    union
    {
        ll point;
        Run seg;
    };
    void read()
    {
        cin >> tag;
        if (tag == 'P')
        {
            ll x;
            cin >> x;
            point = x;
        }
        else
        {
            ll x, d, k;
            cin >> x >> d >> k;
            seg.x = x;
            seg.d = d;
            seg.k = k;
        }
    }
    ll size() const
    {
        return tag == 'P' ? 1 : seg.k;
    }
    ll at(ll i) const
    {
        return tag == 'P' ? point : seg.x + i * seg.d;
    }
};
Record a[N], b[N];
ll first(ll v, ll d, ll k, ll goal)
{
    ll l = 0, r = k;
    while (l < r)
    {
        ll m = (l + r) / 2;
        if (v + m * d >= goal)
            r = m;
        else
            l = m + 1;
    }
    return l;
}
int main()
{
    int n, m;
    ll h;
    cin >> n >> m >> h;
    for (int i = 1; i <= n; ++i)
        a[i].read();
    for (int i = 1; i <= m; ++i)
        b[i].read();
    int i = 1, j = 1;
    ll x = 0, y = 0, p = 0, c = 0, best = 0, pos = 0;
    while (i <= n && j <= m)
    {
        ll k = min(a[i].size() - x, b[j].size() - y);
        ll v = a[i].at(x) - b[j].at(y);
        ll l = 0, r = 0;
        if (k == 1)
            r = abs(v) <= h;
        else
        {
            ll d = a[i].seg.d - b[j].seg.d;
            if (d < 0)
                v = -v, d = -d;
            l = first(v, d, k, -h);
            r = first(v, d, k, h + 1);
        }
        if (l > 0)
            c = 0;
        c += r - l;
        if (c > best)
            best = c, pos = p + r - c + 1;
        if (r < k)
            c = 0;
        p += k;
        x += k;
        y += k;
        if (x == a[i].size())
            ++i, x = 0;
        if (y == b[j].size())
            ++j, y = 0;
    }
    cout << best << " " << pos;
}
