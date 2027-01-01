#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 10;
const long long inf = 1LL << 60;
int to[N][10], c[10];
long long f[2][N];
int main()
{
    int n, m, k, u = 0;
    cin >> n >> m >> k;
    for (int s = 0; s < (1 << m); ++s)
    {
        for (int j = 0; j < m; ++j)
        {
            int t = s & ~((1 << j) - 1);
            to[s][j] = (s ^ (t & -t)) | (1 << j);
        }
    }
    fill(f[0] + 1, f[0] + (1 << m), inf);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 0; j < m; ++j)
            cin >> c[j];
        fill(f[u ^ 1], f[u ^ 1] + (1 << m), inf);
        for (int s = 0; s < (1 << m); ++s)
        {
            if (f[u][s] == inf)
                continue;
            for (int j = 0; j < m; ++j)
            {
                if (c[j] == -1)
                    continue;
                int t = to[s][j];
                f[u ^ 1][t] = min(f[u ^ 1][t], f[u][s] + c[j]);
            }
        }
        u ^= 1;
    }
    long long ans = inf;
    for (int s = 0; s < (1 << m); ++s)
    {
        if (__builtin_popcount(s) == k)
            ans = min(ans, f[u][s]);
    }
    if (ans == inf)
        cout << -1;
    else
        cout << ans;
}
