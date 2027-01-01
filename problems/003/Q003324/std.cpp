#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
const int mod = 1000000007;
struct edge
{
    int x, y, w, len, cnt;
    bool operator<(const edge &b) const
    {
        return w < b.w;
    }
} e[N * 2];
int f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    sort(e + 1, e + m + 1);
    fill(g + 1, g + n + 1, 1);
    for (int l = 1, r; l <= m; l = r)
    {
        r = l;
        while (r <= m && e[r].w == e[l].w)
        {
            e[r].len = f[e[r].x] + 1;
            e[r].cnt = g[e[r].x];
            r++;
        }
        for (int i = l; i < r; ++i)
        {
            int y = e[i].y;
            if (e[i].len > f[y])
            {
                f[y] = e[i].len;
                g[y] = e[i].cnt;
            }
            else if (e[i].len == f[y])
                g[y] = (g[y] + e[i].cnt) % mod;
        }
    }
    int ans = *max_element(f + 1, f + n + 1), cnt = 0;
    for (int i = 1; i <= n; ++i)
        if (ans && f[i] == ans)
            cnt = (cnt + g[i]) % mod;
    cout << ans << " " << cnt;
}
