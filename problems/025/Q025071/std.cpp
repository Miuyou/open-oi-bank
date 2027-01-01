#include <bits/stdc++.h>
using namespace std;
const int N = 10 + 5;
int n, m, a[N][N], row[N], col[N];
long long c[N], d[N], w[N];
int main()
{
    cin >> n >> m;
    for (int j = 1; j <= n; ++j)
    {
        cin >> c[j];
        col[j] = j;
        w[j] = (1 << n) * c[j] + (1 << (j - 1));
    }
    for (int i = 1; i <= m; ++i)
    {
        int l, r, t, b;
        cin >> l >> r >> t >> b;
        row[i] = n + i;
        d[i] = -t * b;
        for (int j = l; j <= r; ++j)
            a[i][j] = t;
    }
    while (true)
    {
        int p = 0, q = 0;
        for (int i = 1; i <= m; ++i)
            if (d[i] < 0)
            {
                p = i;
                break;
            }
        if (!p)
            break;
        for (int j = 1; j <= n; ++j)
        {
            if (a[p][j] > 0 && (!q || w[j] < w[q]))
                q = j;
        }
        if (!q)
        {
            cout << -1 << '\n';
            return 0;
        }
        d[p] = -d[p];
        for (int j = 1; j <= n; ++j)
            if (j != q)
                a[p][j] = -a[p][j];
        for (int i = 1; i <= m; ++i)
            if (i != p)
            {
                d[i] += a[i][q] * d[p];
                for (int j = 1; j <= n; ++j)
                    if (j != q)
                        a[i][j] += a[i][q] * a[p][j];
            }
        for (int j = 1; j <= n; ++j)
            if (j != q)
                w[j] += w[q] * a[p][j];
        swap(row[p], col[q]);
    }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        if (row[i] <= n)
            ans += c[row[i]] * d[i];
    cout << ans << '\n';
}
