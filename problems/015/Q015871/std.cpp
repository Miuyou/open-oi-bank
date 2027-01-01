#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], w[N], d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        cin >> w[i];
    int g = n;
    for (int i = 1; i <= m; ++i)
    {
        cin >> d[i];
        g = gcd(g, d[i]);
    }
    bool ok = n / g % 2 == 0;
    for (int i = 1; i <= m; ++i)
    {
        if (d[i] / g % 2 == 0)
            ok = false;
    }
    if (!ok)
    {
        cout << -1;
        return 0;
    }
    long long ans = 0;
    for (int r = 0; r < g; ++r)
    {
        long long cost[2] = {};
        int t = 0;
        for (int i = r; i < n; i += g)
        {
            cost[(a[i] ^ t) ^ 1] += w[i];
            t ^= 1;
        }
        ans += min(cost[0], cost[1]);
    }
    cout << ans;
}
