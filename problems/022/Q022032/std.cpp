#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
int p[2010], b[2010], c[2010];
long long f[2010][110], g[110];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        cin >> p[i] >> a >> b[i] >> c[i];
        fill(f[i], f[i] + k + 1, inf);
        if (a != -1)
            f[i][0] = a;
    }
    for (int i = n; i; --i)
    {
        if (c[i] <= k)
            f[i][c[i]] = min(f[i][c[i]], 1LL * b[i]);
        if (i == 1)
            break;
        int u = p[i];
        fill(g, g + k + 1, inf);
        for (int s = 0; s <= k; ++s)
            if (f[u][s] != inf)
            {
                for (int t = 0; s + t <= k; ++t)
                {
                    if (f[i][t] != inf)
                        g[s + t] = min(g[s + t], f[u][s] + f[i][t]);
                }
            }
        copy(g, g + k + 1, f[u]);
    }
    int pos = 0;
    for (int i = 1; i <= k; ++i)
    {
        if (f[1][i] < f[1][pos])
            pos = i;
    }
    if (f[1][pos] == inf)
        cout << "-1 0";
    else
        cout << f[1][pos] << " " << pos;
}
