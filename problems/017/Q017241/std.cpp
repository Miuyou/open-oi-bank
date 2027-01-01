#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int p[N], a[N];
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> p[i];
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
    {
        cin >> f[i];
        g[i] = 1;
    }
    for (int i = n; i >= 1; --i)
    {
        if (a[i] < f[i])
            f[i] = a[i], g[i] = 1;
        else if (a[i] == f[i])
            g[i] = (g[i] + 1) % mod;
        if (i > 1)
        {
            f[p[i]] += f[i];
            g[p[i]] = g[p[i]] * g[i] % mod;
        }
    }
    cout << f[1] << " " << g[1];
}
