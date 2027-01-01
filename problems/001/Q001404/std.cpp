#include <bits/stdc++.h>
using namespace std;
int a[110], f[200010], g[200010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int x = 1; x <= m; ++x)
    {
        int d = 1;
        f[x] = x;
        for (int i = 1; i <= n; ++i)
            if (a[i] <= x)
            {
                f[x] = min(f[x], f[x - a[i]] + 1);
                d = max(d, a[i]);
            }
        g[x] = g[x - d] + 1;
        if (g[x] > f[x])
        {
            cout << x << " " << g[x] << " " << f[x];
            return 0;
        }
    }
    cout << 0;
}
