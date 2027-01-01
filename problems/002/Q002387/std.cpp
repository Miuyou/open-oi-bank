#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
const long long inf = 1000000000000000000LL;
long long x[N], d[N], f[N][N], g[N][N];
int main()
{
    int n, s;
    cin >> n >> s;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> d[i];
        for (int j = i; j <= n; ++j)
            f[i][j] = g[i][j] = inf;
    }
    f[s][s] = g[s][s] = 0;
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            if (s < l || r < s)
                continue;
            long long a = min(f[l + 1][r] + x[l + 1] - x[l], g[l + 1][r] + x[r] - x[l]);
            long long b = min(f[l][r - 1] + x[r] - x[l], g[l][r - 1] + x[r] - x[r - 1]);
            if (a <= d[l])
                f[l][r] = a;
            if (b <= d[r])
                g[l][r] = b;
        }
    }
    long long ans = min(f[1][n], g[1][n]);
    cout << (ans == inf ? -1 : ans);
}
