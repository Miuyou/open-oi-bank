#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Row
{
    ll a, u;
    bool operator<(const Row &v) const
    {
        return u * v.a < v.u * a;
    }
} w[200010];
int main()
{
    int n;
    ll t, s = 0, h = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld%lld", &w[i].a, &w[i].u);
        s += w[i].a;
        h += w[i].u;
    }
    if (h < t)
    {
        cout << "-1\n";
        return 0;
    }
    sort(w + 1, w + n + 1);
    long double ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        auto [a, u] = w[i];
        if ((__int128)a * t <= (__int128)u * s)
        {
            ans += (long double)s * s / t;
            break;
        }
        ans += (long double)a * a / u;
        s -= a;
        t -= u;
    }
    printf("%.12Lf\n", ans);
}
