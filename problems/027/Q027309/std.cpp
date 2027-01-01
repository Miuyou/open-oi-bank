#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using Wide = __int128_t;
const int N = 500 + 10;
pair<ll, ll> p[N];
int n;
struct Frac
{
    ll a, b;
    bool operator<(Frac t) const { return Wide(a) * t.b < Wide(t.a) * b; }
};

bool adjacent(int i, int j)
{
    ll x = p[j].first - p[i].first, y = p[j].second - p[i].second;
    Frac l = {-1, 0}, r = {1, 0};
    for (int k = 1; k <= n; ++k)
    {
        if (k == i || k == j)
            continue;
        ll u = p[k].first - p[i].first, v = p[k].second - p[i].second;
        ll a = u * u + v * v - x * u - y * v, b = x * v - y * u;
        if (!b)
        {
            if (a < 0)
                return false;
            continue;
        }
        if (b > 0)
            r = min(r, Frac{a, b});
        else
            l = max(l, Frac{-a, -b});
        if (!(l < r))
            return false;
    }
    return true;
}

int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i].first >> p[i].second;
    sort(p + 1, p + n + 1);
    n = unique(p + 1, p + n + 1) - p - 1;
    int cnt = 0;
    ll ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j < i; ++j)
        {
            if (!adjacent(i, j))
                continue;
            ll x = p[i].first - p[j].first, y = p[i].second - p[j].second;
            ++cnt;
            ans += x * x + y * y;
        }
    }
    cout << cnt << " " << ans << "\n";
    return 0;
}
