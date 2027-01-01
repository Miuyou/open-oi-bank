#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[2][1010], g[2][1010];
int main()
{
    int n, m;
    cin >> n >> m;
    fill(f[0] + 1, f[0] + m + 1, -inf);
    fill(g[0], g[0] + m + 1, -inf);
    for (int i = 1; i <= n; ++i)
    {
        int a, b, w, p = i & 1, q = p ^ 1;
        cin >> a >> b >> w;
        fill(f[p], f[p] + m + 1, -inf);
        fill(g[p], g[p] + m + 1, -inf);
        for (int j = 0; j <= m; ++j)
        {
            if (f[q][j] != -inf && j + a <= m)
                f[p][j + a] = max(f[p][j + a], f[q][j] + w);
            int k = max(0, j - b);
            long long x = max(f[q][j], g[q][j]);
            if (k == 0)
                f[p][0] = max(f[p][0], x);
            else
                g[p][k] = max(g[p][k], x);
        }
    }
    cout << f[n & 1][0];
}
