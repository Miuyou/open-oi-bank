#include <bits/stdc++.h>
using namespace std;
const int inf = 1000000000;
int a[1010], c[130], f[130], g[130];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] %= m;
    }
    fill(f + 1, f + m, inf);
    for (int i = 1; i <= k; ++i)
    {
        for (int r = 0; r < m; ++r)
        {
            c[r] = 0;
            for (int j = i; j <= n; j += k)
                c[r] += (r - a[j] + m) % m;
        }
        fill(g, g + m, inf);
        for (int r = 0; r < m; ++r)
            for (int t = 0; t < m; ++t)
                g[(r + t) % m] = min(g[(r + t) % m], f[r] + c[t]);
        copy(g, g + m, f);
    }
    cout << f[0];
}
