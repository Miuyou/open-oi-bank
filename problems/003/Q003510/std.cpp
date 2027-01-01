#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[1205], g[1205], s[1205], w[1205];
int q[1205];
int main()
{
    int n, m, x, y;
    cin >> n >> m >> x >> y;
    fill(f + 1, f + m + 1, -inf);
    f[x] = 0;
    while (n--)
    {
        int a, b;
        cin >> a >> b;
        for (int j = 1; j <= m; ++j)
        {
            int c;
            scanf("%d", &c);
            s[j] = s[j - 1] + c;
            w[j] = f[j] - s[j - 1];
        }
        int l = 0, r = 0;
        for (int j = 1; j <= m; ++j)
        {
            int k = j - a;
            if (k >= 1 && f[k] != -inf)
            {
                while (l < r && w[q[r - 1]] <= w[k])
                    --r;
                q[r++] = k;
            }
            while (l < r && q[l] < j - b)
                ++l;
            g[j] = l < r ? w[q[l]] + s[j] : -inf;
        }
        for (int j = 1; j <= m; ++j)
            w[j] = f[j] + s[j];
        l = r = 0;
        for (int j = m; j; --j)
        {
            int k = j + a;
            if (k <= m && f[k] != -inf)
            {
                while (l < r && w[q[r - 1]] <= w[k])
                    --r;
                q[r++] = k;
            }
            while (l < r && q[l] > j + b)
                ++l;
            if (l < r)
                g[j] = max(g[j], w[q[l]] - s[j - 1]);
        }
        for (int j = 1; j <= m; ++j)
            f[j] = g[j];
    }
    if (f[y] == -inf)
        cout << "Impossible";
    else
        cout << f[y];
}
