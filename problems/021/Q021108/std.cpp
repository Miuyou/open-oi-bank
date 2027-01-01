#include <bits/stdc++.h>
using namespace std;
const int N = 50010, K = 31;
int a[N], pos[N], k;
long long f[N][K], g[K];
void combine(int x, int y)
{
    for (int t = 0; t <= k; ++t)
    {
        g[t] = 1LL << 60;
        for (int j = 0; j <= t; ++j)
            g[t] = min(g[t], max(f[x][j], f[y][t - j]));
    }
}
int main()
{
    int n;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        pos[a[i]] = i;
    }
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d;
        int p = pos[i];
        if (p == i)
        {
            combine(i, 0);
            for (int t = 0; t <= k; ++t)
                f[0][t] = g[t];
        }
        else
        {
            combine(i, p);
            for (int t = 0; t <= k; ++t)
            {
                f[p][t] = g[t] + d;
                if (t)
                    f[p][t] = min(f[p][t], g[t - 1] + 1);
            }
            pos[a[i]] = p;
            pos[i] = i;
            swap(a[i], a[p]);
        }
    }
    cout << f[0][k] << "\n";
}
