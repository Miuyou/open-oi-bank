#include <bits/stdc++.h>
using namespace std;
const int N = 2510;
const long long inf = 1LL << 60;
long long a[N], b[N], f[N][N];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i], f[i][0] = inf;
    for (int j = 1; j <= m; ++j)
        cin >> b[j], f[0][j] = inf;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
        {
            f[i][j] = min(inf, f[i - 1][j - 1] + abs(a[i] - b[j]));
            if (i > 1)
                f[i][j] = min(f[i][j], f[i - 2][j - 1] + abs(a[i - 1] + a[i] - b[j]) + c);
            if (j > 1)
                f[i][j] = min(f[i][j], f[i - 1][j - 2] + abs(a[i] - b[j - 1] - b[j]) + c);
        }
    cout << (f[n][m] == inf ? -1 : f[n][m]);
}
