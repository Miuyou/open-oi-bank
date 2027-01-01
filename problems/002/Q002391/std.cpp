#include <bits/stdc++.h>
using namespace std;
const int N = 260;
const long long inf = 1LL << 60;
long long s[N], f[N][N], g[N][N];
int main()
{
    int n, a, b;
    cin >> n >> a >> b;
    for (int i = 1; i <= n; ++i)
    {
        cin >> s[i];
        s[i] += s[i - 1];
        g[i][i] = inf;
    }
    for (int len = 2; len <= n; ++len)
    {
        for (int l = 1; l + len - 1 <= n; ++l)
        {
            int r = l + len - 1;
            g[l][r] = inf;
            for (int k = l; k < r; ++k)
                g[l][r] = min(g[l][r], f[l][k] + f[k + 1][r]);
            long long w = s[r] - s[l - 1];
            f[l][r] = g[l][r] + a * w;
            for (int k = l; k < r - 1; ++k)
                f[l][r] = min(f[l][r], f[l][k] + g[k + 1][r] + b * w);
        }
    }
    cout << f[1][n];
}
