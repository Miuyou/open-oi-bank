#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
int n, m, a[160], b[160];
long long f[N], g[N];
void pour(long long h[])
{
    for (int i = 1; i <= n; ++i)
        for (int x = a[i]; x <= m; ++x)
            if (h[x - a[i]] != inf)
                h[x] = min(h[x], h[x - a[i]] + b[i]);
}
int main()
{
    int t, c;
    cin >> n >> m >> t >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    fill(f + 1, f + m + 1, inf);
    pour(f);
    fill(g, g + m + 1, inf);
    for (int x = 0; x <= m; ++x)
        if (f[x] != inf)
            g[m - x] = f[x] + c;
    pour(g);
    cout << (g[t] == inf ? -1 : g[t]);
}
