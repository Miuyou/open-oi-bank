#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        ll n, m, b;
        scanf("%lld%lld%lld", &n, &m, &b);
        ll ans = max(0LL, m - n + 1);
        for (ll d = 2; d / 2 < n; d *= 2)
        {
            ll l = (n + d - 1) / d;
            ll r = min({(n - 1) / (d / 2), m / d, b / (d - 1)});
            if (l <= r)
                ans += r - l + 1;
        }
        printf("%lld\n", ans);
    }
}
