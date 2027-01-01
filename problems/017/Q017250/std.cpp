#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int p[N], a[N], f[N], g[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    fill(g + 1, g + n + 1, k);
    for (int x = n; x >= 1; --x)
    {
        if (a[x] + g[x] <= k)
            g[x] += a[x];
        else
            ++f[x], g[x] = a[x];
        if (x > 1)
        {
            f[p[x]] += f[x];
            g[p[x]] = min(g[p[x]], g[x]);
        }
    }
    cout << f[1];
}
