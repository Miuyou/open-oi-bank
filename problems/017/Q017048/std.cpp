#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int a[100010], b[100010];
long long f[55][3], g[55][3];
int main()
{
    int n, d, k;
    cin >> n >> d >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int j = 0; j <= k; ++j)
        fill(f[j], f[j] + 3, inf);
    f[0][1] = 0;
    for (int r = 1; r <= d; ++r)
    {
        for (int i = r; i <= n; i += d)
        {
            for (int j = 0; j <= k; ++j)
                fill(g[j], g[j] + 3, inf);
            for (int j = 0; j <= k; ++j)
            {
                g[j][0] = f[j][1];
                g[j][1] = f[j][2];
                long long v = min(f[j][1], f[j][2]);
                g[j][2] = min(g[j][2], v + a[i]);
                if (j < k)
                    g[j + 1][2] = min(v, f[j][0]) + b[i];
            }
            memcpy(f, g, sizeof(f));
        }
        for (int j = 0; j <= k; ++j)
        {
            f[j][1] = min(f[j][1], f[j][2]);
            f[j][0] = f[j][2] = inf;
        }
    }
    long long ans = inf;
    for (int j = 0; j <= k; ++j)
        ans = min(ans, f[j][1]);
    cout << ans;
}
