#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, mod = 998244353;
int n, a[N], b[N];
bool vis[N];
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        a[i] %= mod;
    }
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        b[i] %= mod;
    }
    for (int p = 2; p <= n; ++p)
        if (!vis[p])
        {
            for (int i = 1; i <= n / p; ++i)
            {
                int x = i * p;
                if (i > 1)
                    vis[x] = 1;
                a[x] = (a[x] + a[i]) % mod;
                b[x] = (b[x] + b[i]) % mod;
            }
        }
    for (int i = 1; i <= n; ++i)
        a[i] = 1LL * a[i] * b[i] % mod;
    for (int p = 2; p <= n; ++p)
        if (!vis[p])
        {
            for (int i = n / p; i >= 1; --i)
            {
                int x = i * p;
                a[x] = (a[x] - a[i] + mod) % mod;
            }
        }
    for (int i = 1; i <= n; ++i)
        cout << a[i] << (i == n ? '\n' : ' ');
}
