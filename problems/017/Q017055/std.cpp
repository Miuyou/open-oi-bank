#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
struct node
{
    int x, y, t;
    bool operator<(const node &b) const { return x < b.x; }
} a[4010];
int f[5010], g[5010];
int main()
{
    int n, d, m = 0;
    cin >> n >> d;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i].x >> a[i].y >> a[i].t;
        m = max(m, a[i].y);
    }
    sort(a + 1, a + n + 1);
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        fill(g, g + m + 1, 0);
        int y = a[i].y, t = a[i].t;
        for (int j = 0; j <= m; ++j)
        {
            int u = max(j, y);
            if (t != 0)
                g[u] = (g[u] + f[j]) % mod;
            if (t != 1 && j < y + d)
                g[j] = (g[j] + f[j]) % mod;
        }
        copy(g, g + m + 1, f);
    }
    int ans = 0;
    for (int i = 0; i <= m; ++i)
        ans = (ans + f[i]) % mod;
    cout << ans;
}
