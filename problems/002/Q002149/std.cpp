#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll a[300010];
int main()
{
    int n;
    ll t;
    cin >> n >> t;
    ll p = -1000000000, s = 0, b = -n, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%lld", &a[i]);
        s += a[i] - p;
    }
    sort(a + 1, a + n + 1);
    a[n + 1] = 1000000001;
    for (int i = 1; i <= n + 1; ++i)
    {
        ll d = a[i] - p;
        if (!b)
        {
            if (s == t)
                ans += d;
        }
        else if ((t - s) % b == 0)
        {
            ll x = (t - s) / b;
            if (0 <= x && x < d)
                ++ans;
        }
        s += b * d;
        p = a[i];
        b += 2;
    }
    cout << ans << "\n";
}
