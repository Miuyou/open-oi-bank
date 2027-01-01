#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll u, v, a, b, c;
    int q;
    cin >> u >> v >> a >> b >> c >> q;
    ll m = a * a + b * b;
    while (q--)
    {
        ll h;
        scanf("%lld", &h);
        if (!b)
        {
            puts("1");
            continue;
        }
        ll s = b * h + c, t = m * u + a * s;
        ll w = m * (u * u + (h - v) * (h - v)) - s * s;
        __int128 d = (__int128)t * t - (__int128)b * b * w;
        printf("%d\n", d > 0 ? 2 : d == 0 ? 1
                                          : 0);
    }
}
