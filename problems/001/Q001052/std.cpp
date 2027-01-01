#include <bits/stdc++.h>
using namespace std;
int a[205][17], best[17], f[1 << 16];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < m; ++j)
        {
            cin >> a[i][j];
            best[j] = max(best[j], a[i][j]);
        }
    int sum = 0, all = 0;
    for (int j = 0; j < m; ++j)
        if (best[j])
        {
            sum += best[j];
            all |= 1 << j;
        }
    for (int s = 1; s < (1 << m); ++s)
        f[s] = n + 1;
    for (int i = 1; i <= n; ++i)
    {
        int t = 0;
        for (int j = 0; j < m; ++j)
            if (best[j] && a[i][j] == best[j])
                t |= 1 << j;
        for (int s = (1 << m) - 1; s >= 0; --s)
            f[s | t] = min(f[s | t], f[s] + 1);
    }
    cout << sum << ' ' << f[all];
}
