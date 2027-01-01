#include <bits/stdc++.h>
using namespace std;
const int N = 1000010, p = 998244353;
int c[N], mu[N];
long long f[N], g[N];
int main()
{
    int n, k, m = 1;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        ++c[x];
        m = max(m, x);
        f[i] = f[i - 1] * i % p;
    }
    g[n] = 1;
    long long a = f[n];
    for (int i = p - 2; i; i >>= 1, a = a * a % p)
        if (i & 1)
            g[n] = g[n] * a % p;
    for (int i = n; i; --i)
        g[i - 1] = g[i] * i % p;
    mu[1] = 1;
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        if (mu[i])
        {
            int t = c[i];
            for (int j = i + i; j <= m; j += i)
            {
                mu[j] -= mu[i];
                t += c[j];
            }
            if (t >= k)
                ans = (ans + mu[i] * f[t] * g[k] % p * g[t - k]) % p;
        }
    cout << (ans + p) % p;
}
