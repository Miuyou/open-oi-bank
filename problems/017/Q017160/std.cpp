#include <bits/stdc++.h>
using namespace std;
const int M = 5010;
struct node
{
    int d, c, w;
    bool operator<(const node &b) const { return d < b.d; }
};
vector<node> a[2];
long long f[M], g[2][M], h[2][M];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x, c, w;
        cin >> x >> c >> w;
        a[x > 0].push_back({abs(x), c, w});
    }
    for (int t = 0; t < 2; ++t)
    {
        sort(a[t].begin(), a[t].end());
        fill(f + 1, f + m + 1, -1);
        f[0] = 0;
        for (auto z : a[t])
        {
            for (int j = m; j >= z.c; --j)
            {
                if (f[j - z.c] < 0)
                    continue;
                long long v = f[j - z.c] + z.w;
                if (j + z.d <= m)
                    g[t][j + z.d] = max(g[t][j + z.d], v);
                if (j + 2 * z.d <= m)
                    h[t][j + 2 * z.d] = max(h[t][j + 2 * z.d], v);
                f[j] = max(f[j], v);
            }
        }
        for (int j = 1; j <= m; ++j)
        {
            g[t][j] = max(g[t][j], g[t][j - 1]);
            h[t][j] = max(h[t][j], h[t][j - 1]);
        }
    }
    long long ans = 0;
    for (int j = 0; j <= m; ++j)
    {
        ans = max(ans, g[0][j] + h[1][m - j]);
        ans = max(ans, h[0][j] + g[1][m - j]);
    }
    cout << ans;
}
