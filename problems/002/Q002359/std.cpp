#include <bits/stdc++.h>
using namespace std;
const int N = 50005;
const int inf = 1000000000;
int a[155], f[N], g[N];
int main()
{
    int n, m, t, s = 0;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s += a[i];
    }
    fill(f + 1, f + s + 1, inf);
    fill(g + 1, g + s + 1, inf);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = s; j >= a[i]; --j)
            f[j] = min(f[j], f[j - a[i]] + 1);
    }
    for (int i = 1; i <= m; ++i)
    {
        int b;
        cin >> b;
        for (int j = b; j <= s; ++j)
            g[j] = min(g[j], g[j - b] + 1);
    }
    int ans = inf;
    for (int x = t; x <= s; ++x)
        ans = min(ans, f[x] + g[x - t]);
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
