#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int p[N], a[N], c[N], d[N], q[N];
long long f[N][N], s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p[i];
        ++d[p[i]];
    }
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> f[i][a[i]];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    int l = 1, r = 0;
    for (int i = 1; i <= n; ++i)
        if (!d[i])
            q[++r] = i;
    while (l <= r)
    {
        int y = q[l++], x = p[y];
        long long t = -1;
        for (int j = 1; j <= m; ++j)
        {
            f[x][j] += max(f[y][j] + c[y], t);
            t = max(t, f[y][j]);
        }
        if (!--d[x])
            q[++r] = x;
    }
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
        if (d[i])
        {
            fill(s + 1, s + m + 1, 0);
            for (int x = i; d[x]; x = p[x])
            {
                d[x] = 0;
                for (int j = 1; j <= m; ++j)
                    s[j] += f[x][j] + c[x];
            }
            ans += *max_element(s + 1, s + m + 1);
        }
    cout << ans;
}
