#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
const long long inf = 1LL << 60;
int a[N][N];
long long f[N][N], g[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
        {
            cin >> a[i][j];
            if (i == 1 && j == 1)
                continue;
            f[i][j] = j == 1 ? inf : min(f[i][j - 1], g[i][j - 1] + a[i][j - 1]);
            g[i][j] = i == 1 ? inf : min(g[i - 1][j], f[i - 1][j] + a[i - 1][j]);
        }
    }
    cout << min(f[n][m], g[n][m]);
}
