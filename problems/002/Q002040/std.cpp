#include <bits/stdc++.h>
using namespace std;
int a[3010];
bool f[3010][2010];
int main()
{
    int n, m, t;
    cin >> n >> m >> t;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] = (a[i] % m + m) % m;
    }
    f[n + 1][0] = true;
    for (int i = n; i; --i)
    {
        for (int r = 0; r < m; ++r)
        {
            int u = (r - a[i] + m) % m, v = (r + a[i]) % m;
            f[i][r] = f[i + 1][u] || f[i + 1][v];
        }
    }
    if (!f[1][t])
    {
        cout << -1;
        return 0;
    }
    for (int i = 1; i <= n; ++i)
    {
        int u = (t - a[i] + m) % m;
        if (f[i + 1][u])
        {
            cout << '+';
            t = u;
        }
        else
        {
            cout << '-';
            t = (t + a[i]) % m;
        }
    }
}
