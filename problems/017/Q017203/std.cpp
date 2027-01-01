#include <bits/stdc++.h>
using namespace std;
const int N = 2010;
int p[N], a[N], d[N], w[N], q[N];
long long f[N][N], s[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> d[i];
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    for (int x = n; x >= 1; --x)
    {
        copy(f[x], f[x] + m + 1, s);
        int l = 1, r = 0, u = 0;
        for (int t = 0; t <= m; ++t)
        {
            while (u <= m && u <= t + d[x])
            {
                while (l <= r && s[q[r]] <= s[u])
                    --r;
                q[++r] = u++;
            }
            while (q[l] < t)
                ++l;
            f[x][t] = s[q[l]] + (t == a[x] ? w[x] : 0);
            if (x > 1)
                f[p[x]][t] += f[x][t];
        }
    }
    cout << f[1][0];
}
