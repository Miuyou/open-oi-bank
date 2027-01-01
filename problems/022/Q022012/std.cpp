#include <bits/stdc++.h>
using namespace std;
const int N = 10010, M = 16;
int a[N][M], r[N], s[N], lg[1025], cnt[1 << M], f[1 << M][M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 2; i <= 1024; i *= 2)
        lg[i] = lg[i / 2] + 1;
    for (int i = 1; i <= n; ++i)
    {
        for (int x = 0; x < m; ++x)
        {
            cin >> a[i][x];
            r[i] += a[i][x];
            if (a[i][x])
                s[i] |= 1 << x;
        }
        ++cnt[s[i]];
        for (int x = 0; x < m; ++x)
            if (a[i][x])
                f[s[i]][x] += lg[r[i]] - lg[a[i][x]];
    }
    for (int b = 0; b < m; ++b)
    {
        for (int u = 0; u < (1 << m); ++u)
            if (!(u >> b & 1))
            {
                int v = u | (1 << b);
                cnt[u] += cnt[v];
                for (int x = 0; x < m; ++x)
                    f[u][x] += f[v][x];
            }
    }
    long long num = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int u = s[i];
        num += cnt[u] - 1;
        for (int x = 0; x < m; ++x)
            if (a[i][x])
            {
                int w = lg[r[i]] - lg[a[i][x]];
                ans += 1LL * a[i][x] * (f[u][x] - cnt[u] * w);
            }
    }
    cout << num << " " << ans;
}
