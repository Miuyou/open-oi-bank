#include <bits/stdc++.h>
using namespace std;
const int N = 1510;
const long long inf = 1LL << 60;
int a[N], b[N];
long long f[N][N], g[N][N];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= m; ++i)
        cin >> b[i];
    for (int i = 0; i <= n; ++i)
        for (int j = 0; j <= m; ++j)
        {
            if (!i && !j)
                continue;
            f[i][j] = i ? min(f[i - 1][j], g[i - 1][j] + c) + abs(i + j - a[i]) : inf;
            g[i][j] = j ? min(g[i][j - 1], f[i][j - 1] + c) + abs(i + j - b[j]) : inf;
        }
    cout << min(f[n][m], g[n][m]);
}
