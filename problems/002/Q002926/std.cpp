#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 3005;
const ll inf = 1LL << 60;
int a[N], c[N];
ll f[N], g[N];
int main()
{
    int n, t, v = 0;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i] >> c[i];
        v = max(v, a[i]);
    }
    fill(f + 1, f + v + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        copy(f, f + v + 1, g);
        for (int j = 0; j <= v; ++j)
            if (f[j] != inf)
            {
                int k = gcd(j, a[i]);
                g[k] = min(g[k], f[j] + c[i]);
            }
        copy(g, g + v + 1, f);
    }
    ll ans = inf;
    for (int i = 1; i <= v; ++i)
        if (t % i == 0)
            ans = min(ans, f[i]);
    cout << (ans == inf ? -1 : ans) << '\n';
}
