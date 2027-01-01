#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int d[41], g[N][41], a[N], b[N], id[N], v[41], cnt[41];
int main()
{
    int n, m, h = 0;
    cin >> n >> m;
    for (int j = 1; j <= m; ++j)
    {
        cin >> d[j];
        id[d[j]] = j;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        h = max(h, a[i]);
    }
    for (int x = 1; x <= h; ++x)
    {
        fill(cnt, cnt + m + 1, 0);
        for (int j = 1; j <= m && d[j] <= x; ++j)
        {
            v[j] = g[x - d[j]][j];
            ++cnt[v[j]];
        }
        int u = 0;
        while (cnt[u])
            ++u;
        g[x][0] = u;
        for (int j = 1; j <= m; ++j)
        {
            g[x][j] = u;
            if (d[j] <= x && cnt[v[j]] == 1)
                g[x][j] = min(u, v[j]);
        }
    }
    int s = 0, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        b[i] = id[x];
        s ^= g[a[i]][b[i]];
    }
    for (int i = 1; i <= n; ++i)
    {
        int t = s ^ g[a[i]][b[i]];
        for (int j = 1; j <= m && d[j] <= a[i]; ++j)
            if (j != b[i] && g[a[i] - d[j]][j] == t)
                ++ans;
    }
    cout << ans;
}
