#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
int n, b[N], f[N], cnt[N], zero[N];
long long fac[N], inv[N];
long long power(long long a, int e)
{
    long long s = 1;
    while (e)
    {
        if (e & 1)
            s = s * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return s;
}
void add(int x)
{
    for (int i = x; i <= n; i += i & -i)
        ++f[i];
}
int sum(int x)
{
    int s = 0;
    for (int i = x; i; i -= i & -i)
        s += f[i];
    return s;
}
int main()
{
    int k;
    cin >> n >> k;
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        cin >> b[i];
        ++cnt[b[i]];
        fac[i] = fac[i - 1] * i % mod;
    }
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
    {
        inv[i - 1] = inv[i] * i % mod;
        cnt[i] += cnt[i + 1];
    }
    for (int i = 1; i <= n; ++i)
    {
        int v = b[i], d = i - 1 - sum(v);
        if (!d)
            ++zero[v];
        else if (d + k > cnt[v + 1])
        {
            cout << 0 << "\n";
            return 0;
        }
        add(v);
    }
    long long ans = 1;
    for (int v = 1; v <= n; ++v)
    {
        int z = zero[v], h = min(k, cnt[v + 1]);
        ans = ans * fac[z + h] % mod * inv[z] % mod * inv[h] % mod;
    }
    cout << ans << "\n";
}
