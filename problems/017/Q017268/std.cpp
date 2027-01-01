#include <bits/stdc++.h>
using namespace std;
const int N = 510;
char a[N][N];
long long f[N], g[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> (a[i] + 1);
        f[i] = 1;
    }
    for (int t = 1; t <= 2; ++t)
    {
        fill(g + 1, g + m + 1, 0);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                if (a[i][j] == '1')
                    g[j] += f[i];
        fill(f + 1, f + n + 1, 0);
        for (int i = 1; i <= n; ++i)
            for (int j = 1; j <= m; ++j)
                if (a[i][j] == '2')
                    f[i] += g[j];
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        ans += f[i];
        for (int j = i + 1; j <= n; ++j)
        {
            int x = 0, y = 0;
            for (int k = 1; k <= m; ++k)
            {
                if (a[i][k] == '1' && a[j][k] == '2')
                    ++x;
                if (a[i][k] == '2' && a[j][k] == '1')
                    ++y;
            }
            ans -= 2 * x * y;
        }
    }
    cout << ans;
}
