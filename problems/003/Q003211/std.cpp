#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Point = array<ll, 3>;
map<Point, int> cnt;
int main()
{
    int n;
    Point v;
    ll d;
    cin >> n >> v[0] >> v[1] >> v[2] >> d;
    ll s = 0, ans = 0;
    for (ll x : v)
        s += x * x;
    while (n--)
    {
        Point p, q;
        ll t = d;
        for (int i = 0; i < 3; ++i)
        {
            scanf("%lld", &p[i]);
            t += p[i] * v[i];
        }
        bool ok = true;
        for (int i = 0; i < 3; ++i)
        {
            ll z = 2 * t * v[i];
            if (z % s)
                ok = false;
            q[i] = p[i] - z / s;
        }
        if (ok && cnt.count(q))
            ans += cnt[q];
        ++cnt[p];
    }
    cout << ans << "\n";
}
