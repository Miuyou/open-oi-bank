#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll a[3];
    int q;
    cin >> a[0] >> a[1] >> a[2] >> q;
    while (q--)
    {
        ll v[3], d, h[8];
        scanf("%lld%lld%lld%lld", &v[0], &v[1], &v[2], &d);
        int ans = 0;
        for (int i = 0; i < 8; ++i)
        {
            h[i] = -d;
            for (int j = 0; j < 3; ++j)
                if (i >> j & 1)
                    h[i] += a[j] * v[j];
            ans += h[i] == 0;
        }
        for (int i = 0; i < 8; ++i)
            for (int j = 0; j < 3; ++j)
                if (!(i >> j & 1))
                {
                    ll x = h[i], y = h[i | (1 << j)];
                    ans += (x < 0 && y > 0) || (x > 0 && y < 0);
                }
        printf("%d\n", ans);
    }
}
