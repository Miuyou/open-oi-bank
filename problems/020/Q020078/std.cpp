#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int N = 4010, mod = 998244353;
ll a[N], b[N], f[N], g[N], inv[N];
int main()
{
    int n;
    cin >> n >> f[0];
    for (int i = 0; i < n; ++i)
        cin >> a[i];
    for (int i = 0; i < n; ++i)
        cin >> b[i];
    inv[1] = 1;
    for (int i = 2; i <= n; ++i)
        inv[i] = mod - mod / i * inv[mod % i] % mod;
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j <= i; ++j)
            g[i] = (g[i] + f[j] * f[i - j]) % mod;
        ll v = b[i];
        for (int j = 0; j <= i; ++j)
            v = (v + a[j] * g[i - j]) % mod;
        f[i + 1] = v * inv[i + 1] % mod;
    }
    for (int i = 0; i <= n; ++i)
    {
        if (i)
            cout << " ";
        cout << f[i];
    }
    cout << "\n";
}
