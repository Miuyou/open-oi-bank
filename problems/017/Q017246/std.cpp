#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int p[N], d[N];
long long f[N][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i <= n; ++i)
        for (int j = 0; j < m; ++j)
            cin >> f[i][j];
    for (int y = n; y > 1; --y)
    {
        int u = 0;
        for (int j = 1; j < m; ++j)
            if (f[y][j] < f[y][u])
                u = j;
        long long v = 1LL << 60;
        for (int j = 0; j < m; ++j)
            if (j != u)
                v = min(v, f[y][j]);
        for (int j = 0; j < m; ++j)
        {
            if ((j + d[y]) % m == u)
                f[p[y]][j] += v;
            else
                f[p[y]][j] += f[y][u];
        }
    }
    cout << *min_element(f[1], f[1] + m);
}
