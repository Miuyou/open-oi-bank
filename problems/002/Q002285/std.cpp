#include <bits/stdc++.h>
using namespace std;
const int N = 2005;
const long long inf = 1LL << 60;
int a[N], b[N];
long long f[2][N];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 0; i <= c; ++i)
        cin >> a[i];
    for (int i = 0; i <= n; ++i)
        cin >> b[i];
    for (int i = 0; i <= n; ++i)
    {
        int u = i & 1;
        for (int j = 0; j <= c; ++j)
        {
            if (!i && !j)
                continue;
            f[u][j] = inf;
            if (i && j + 2 <= c)
                f[u][j] = min(f[u][j], f[u ^ 1][j + 2] + a[j]);
            if (j)
                f[u][j] = min(f[u][j], f[u][j - 1] + b[i]);
        }
    }
    if (f[n & 1][m] == inf)
        cout << -1;
    else
        cout << f[n & 1][m];
}
