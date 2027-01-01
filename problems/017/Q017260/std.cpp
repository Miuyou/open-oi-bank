#include <bits/stdc++.h>
using namespace std;
const int N = 500010, mod = 1000000007;
int a[N], g[N];
long long f[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        f[i] = -(1LL << 60);
    }
    f[1] = a[1];
    g[1] = 1;
    for (int x = 1; x <= n; ++x)
    {
        for (int y = x + x; y <= n; y += x)
        {
            long long t = f[x] + a[y];
            if (t > f[y])
                f[y] = t, g[y] = g[x];
            else if (t == f[y])
                g[y] = (g[y] + g[x]) % mod;
        }
    }
    cout << f[n] << " " << g[n];
}
