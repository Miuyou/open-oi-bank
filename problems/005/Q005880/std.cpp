#include <bits/stdc++.h>
using namespace std;
int f[3010], a[3010];
int main()
{
    int n, g = 0, c = 0, m = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        g = gcd(g, a[i]);
        m = max(m, a[i]);
    }
    for (int i = 1; i <= n; ++i)
        c += a[i] == g;
    if (c)
    {
        cout << n - c;
        return 0;
    }
    fill(f + 1, f + m + 1, n + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= m; ++j)
            if (f[j] <= n)
            {
                int x = gcd(j, a[i]);
                f[x] = min(f[x], f[j] + 1);
            }
        f[a[i]] = 1;
    }
    cout << f[g] + n - 2;
}
