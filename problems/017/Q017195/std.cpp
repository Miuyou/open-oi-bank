#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
const long long inf = 1LL << 60;
int n, a[N], b[N], g[N];
long long f[N];
long long cost(int l, int r)
{
    int x = b[l], y = b[l];
    for (int i = l + 1; i <= r; ++i)
    {
        x = min(x, b[i]);
        y = max(y, b[i]);
    }
    return 1LL * (y - x) * (y - x);
}
void update(long long &v, int &c, long long w, int t)
{
    if (w < v)
    {
        v = w;
        c = t;
    }
    else if (w == v)
        c = (c + t) % mod;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    long long ans = inf;
    int cnt = 0;
    for (int d = 2; d <= 4; ++d)
        for (int j = 0; j < d; ++j)
        {
            int m = n - d;
            for (int i = 1; i <= n; ++i)
                b[i] = a[(i + d - j - 1) % n + 1];
            f[0] = 0;
            g[0] = 1;
            for (int i = 1; i <= m; ++i)
            {
                f[i] = inf;
                g[i] = 0;
                for (int t = 2; t <= 4 && t <= i; ++t)
                    if (f[i - t] != inf)
                        update(f[i], g[i], f[i - t] + cost(i - t + 1, i), g[i - t]);
            }
            if (f[m] != inf)
                update(ans, cnt, f[m] + cost(m + 1, n), g[m]);
        }
    cout << ans << " " << cnt;
}
