#include <bits/stdc++.h>
using namespace std;
long long f[45][3010];
int main()
{
    int n, k, m;
    long long h;
    cin >> n >> k >> m >> h;
    for (int i = 0; i <= k; ++i)
        fill(f[i], f[i] + m + 1, -1);
    f[0][0] = 0;
    for (int i = 1; i <= n; ++i)
    {
        int w, v;
        cin >> w >> v;
        for (int t = min(i, k); t >= 1; --t)
            for (int j = m; j >= w; --j)
                if (f[t - 1][j - w] >= 0)
                    f[t][j] = max(f[t][j], f[t - 1][j - w] + v);
    }
    for (int j = 1; j <= m; ++j)
    {
        if (f[k][j] >= h + j * j)
        {
            cout << j;
            return 0;
        }
    }
    cout << -1;
}
