#include <bits/stdc++.h>
using namespace std;
int a[15], f[100010][15];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int j = 1; j <= m; ++j)
        for (int t = 0; t <= n; ++t)
        {
            f[j][t] = -1;
            for (int i = 1; i <= n; ++i)
                if (i != t && a[i] <= j && f[j - a[i]][i] >= 0)
                    f[j][t] = max(f[j][t], 1 + f[j - a[i]][i]);
        }
    if (f[m][0] < 0)
    {
        cout << "NONE";
        return 0;
    }
    int t = 0;
    while (m)
    {
        for (int i = 1; i <= n; ++i)
        {
            if (i == t || a[i] > m || f[m - a[i]][i] + 1 != f[m][t])
                continue;
            cout << char('a' + i - 1);
            m -= a[i];
            t = i;
            break;
        }
    }
}
