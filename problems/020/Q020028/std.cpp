#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Rect
{
    ll l, d, r, u;
    bool contains(Rect y) const
    {
        return l <= y.l && d <= y.d && r >= y.r && u >= y.u;
    }
};
struct Window
{
    ll p[4], v[4];
    Rect get(ll t) const
    {
        return {p[0] + v[0] * t, p[1] + v[1] * t, p[2] + v[2] * t, p[3] + v[3] * t};
    }
};
Window a, b;
ll T, ans[8];
vector<ll> s;
int kind(Rect x, Rect y)
{
    ll w = min(x.r, y.r) - max(x.l, y.l);
    ll h = min(x.u, y.u) - max(x.d, y.d);
    if (w < 0 || h < 0)
        return 1;
    if (!w && !h)
        return 2;
    if (!w || !h)
        return 3;
    bool u = x.contains(y), v = y.contains(x);
    if (u && v)
        return 7;
    if (u)
        return 5;
    if (v)
        return 6;
    return 4;
}
void split(ll p, ll v)
{
    if (!v)
        return;
    if (v < 0)
    {
        p = -p;
        v = -v;
    }
    for (int k = 0; k <= 1; ++k)
    {
        ll l = 0, r = T + 1;
        while (l < r)
        {
            ll m = (l + r) / 2;
            if (p + v * m >= k)
                r = m;
            else
                l = m + 1;
        }
        s.push_back(l);
    }
}
int main()
{
    cin >> T;
    for (ll &x : a.p)
        cin >> x;
    for (ll &x : a.v)
        cin >> x;
    for (ll &x : b.p)
        cin >> x;
    for (ll &x : b.v)
        cin >> x;
    s = {0, T + 1};
    for (int i = 0; i < 4; ++i)
        for (int j = i % 2; j < 4; j += 2)
            split(a.p[i] - b.p[j], a.v[i] - b.v[j]);
    sort(s.begin(), s.end());
    s.erase(unique(s.begin(), s.end()), s.end());
    for (int i = 1; i < (int)s.size(); ++i)
    {
        ll t = s[i - 1];
        ans[kind(a.get(t), b.get(t))] += s[i] - t;
    }
    for (int i = 1; i <= 7; ++i)
        cout << ans[i] << (i == 7 ? '\n' : ' ');
}
