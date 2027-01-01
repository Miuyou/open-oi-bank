#include <bits/stdc++.h>
using namespace std;
int n, k, t, c[6], a[6], x[10], y[10];
bool dfs(int d, int lim)
{
    for (int i = 1; i <= n; ++i)
        if (a[i] == t)
            return true;
    if (d == lim)
        return false;
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= n; ++j)
        {
            if (i == j)
                continue;
            int w = min(a[i], c[j] - a[j]);
            if (!w)
                continue;
            a[i] -= w;
            a[j] += w;
            x[d] = i;
            y[d] = j;
            if (dfs(d + 1, lim))
                return true;
            a[i] += w;
            a[j] -= w;
        }
    return false;
}
int main()
{
    cin >> n >> k >> t;
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    a[1] = c[1];
    for (int d = 0; d <= k; ++d)
        if (dfs(0, d))
        {
            cout << d << "\n";
            for (int i = 0; i < d; ++i)
                cout << x[i] << " " << y[i] << "\n";
            return 0;
        }
    cout << -1;
}
