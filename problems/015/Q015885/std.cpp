#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Group
{
    ll t, s, c;
};
void append(vector<Group> &v, Group x)
{
    if (v.empty() || v.back().t != x.t)
    {
        v.push_back(x);
        return;
    }
    Group &y = v.back();
    if (x.s > y.s)
        y = x;
    else if (x.s == y.s)
        y.c += x.c;
}
int main()
{
    int n;
    ll h;
    cin >> n >> h;
    vector<Group> f, g;
    ll best = -(1LL << 60), cnt = 0;
    for (int i = 1; i <= n; ++i)
    {
        ll a, w;
        cin >> a >> w;
        g.clear();
        if (a <= h)
            append(g, {a, w, 1});
        for (Group x : f)
        {
            ll t = x.t / gcd(x.t, a) * a;
            if (t <= h)
                append(g, {t, x.s + w, x.c});
        }
        f.swap(g);
        for (Group x : f)
        {
            ll z = x.s - x.t;
            if (z > best)
                best = z, cnt = x.c;
            else if (z == best)
                cnt += x.c;
        }
    }
    if (!cnt)
        best = 0;
    cout << best << " " << cnt;
}
