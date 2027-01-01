#include <bits/stdc++.h>
using namespace std;
const int N = 310;
const long long inf = 1LL << 60;
int w[N], q[N];
long long f[2][N][N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= n; ++i)
    {
        int a, d, t = i % 2;
        cin >> a >> d;
        for (int x = 1; x <= m; ++x)
            cin >> w[x];
        for (int j = 0; j <= k; ++j)
            fill(f[t][j] + 1, f[t][j] + m + 1, -inf);
        if (i == 1)
        {
            for (int x = 1; x <= m; ++x)
                if (x == a || k)
                    f[t][x != a][x] = w[x];
            continue;
        }
        for (int j = 0; j <= k; ++j)
        {
            int l = 1, r = 0, y = 1;
            for (int x = 1; x <= m; ++x)
            {
                while (y <= min(m, x + d))
                {
                    long long v = f[1 - t][j][y];
                    while (l <= r && f[1 - t][j][q[r]] <= v)
                        --r;
                    q[++r] = y++;
                }
                while (q[l] < x - d)
                    ++l;
                int u = j + (x != a);
                long long v = f[1 - t][j][q[l]];
                if (u <= k && v != -inf)
                    f[t][u][x] = v + w[x];
            }
        }
    }
    long long ans = -inf;
    for (int j = 0; j <= k; ++j)
        for (int x = 1; x <= m; ++x)
            ans = max(ans, f[n % 2][j][x]);
    if (ans == -inf)
        cout << "NONE";
    else
        cout << ans;
}
