#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N], f[N], id[N];
int main()
{
    int n, m = 0, g = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        if (!c[a[i]])
            id[++m] = a[i];
        ++c[a[i]];
    }
    for (int i = 1; i <= m; ++i)
        g = gcd(g, c[id[i]]);
    int len = n / g, ans = 0;
    long long sum = 0;
    for (int k = 1; k < n; ++k)
    {
        ++f[a[k]];
        if (k % len)
            continue;
        bool ok = 1;
        for (int i = 1; i <= m; ++i)
        {
            int u = id[i];
            if (1LL * n * f[u] != 1LL * k * c[u])
            {
                ok = 0;
                break;
            }
        }
        if (ok)
        {
            ++ans;
            sum += k;
        }
    }
    cout << ans << " " << sum;
}
