#include <bits/stdc++.h>
using namespace std;
const int mod = 998244353;
struct job
{
    int d, t, id;
    bool operator<(const job &b) const
    {
        if (t != b.t)
            return t < b.t;
        return id < b.id;
    }
} a[160];
int f[510];
int main()
{
    int n, b, m = 0;
    cin >> n >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].d >> a[i].t;
        a[i].id = i;
        m += a[i].d;
    }
    sort(a + 1, a + n + 1);
    int ans = 0;
    for (int t = 1; t <= m; ++t)
    {
        f[0] = 1;
        for (int j = 1; j <= t; ++j)
            f[j] = 0;
        for (int i = 1; i <= n; ++i)
        {
            int d = a[i].d;
            for (int j = t - d; j >= 0; --j)
            {
                int lim = a[i].t + (2 * j >= t ? b : 0);
                if (j + d <= lim)
                    f[j + d] = (f[j + d] + f[j]) % mod;
            }
        }
        ans = (ans + f[t]) % mod;
    }
    cout << ans;
}
