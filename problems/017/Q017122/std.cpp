#include <bits/stdc++.h>
using namespace std;
const int N = 5010;
const long long inf = 1LL << 60;
int a[N], g[N], w[N], b[N];
long long f[N][2];
int main()
{
    int n, m, c;
    cin >> n >> m >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> g[i] >> w[i];
    for (int j = 1; j <= m; ++j)
    {
        cin >> b[j];
        f[j][0] = f[j][1] = inf;
    }
    for (int i = 1; i <= n; ++i)
    {
        int t = g[i];
        for (int j = min(i, m); j >= 1; --j)
        {
            if (a[i] < b[j])
                continue;
            long long v = min(f[j - 1][t], f[j - 1][1 - t] + c);
            f[j][t] = min(f[j][t], v + w[i]);
        }
    }
    long long ans = min(f[m][0], f[m][1]);
    cout << (ans == inf ? -1 : ans);
}
