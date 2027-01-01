#include <bits/stdc++.h>
using namespace std;
const int N = 1810;
long long a[N][N], b[N], c[N];
int id[N];
int main()
{
    int m, n, ans = 0;
    cin >> m >> n;
    for (int j = 1; j <= n; ++j)
        cin >> c[j];
    for (int i = 1; i <= m; ++i)
    {
        cin >> b[i];
        for (int j = 1; j <= n; ++j)
        {
            cin >> a[i][j];
            if (a[i][j] <= 0)
                continue;
            int h = id[j];
            if (!h || b[i] * a[h][j] < b[h] * a[i][j])
                id[j] = i;
        }
    }
    for (int i = 1; i <= m; ++i)
    {
        int t = 0;
        for (int j = 1; j <= n; ++j)
        {
            if (c[j] <= 0)
                continue;
            if (!t || a[i][j] * c[t] < a[i][t] * c[j])
                t = j;
        }
        if (!t || a[i][t] <= 0)
            continue;
        bool ok = 1;
        for (int k = 1; k <= n; ++k)
        {
            if (c[k] * a[i][t] > c[t] * a[i][k])
                ok = 0;
        }
        if (!ok)
            continue;
        for (int j = 1; j <= n; ++j)
        {
            if (c[j] <= 0 || a[i][j] * c[t] != a[i][t] * c[j])
                continue;
            int h = id[j];
            if (b[i] * a[h][j] == b[h] * a[i][j])
                ++ans;
        }
    }
    cout << ans;
}
