#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
long long power(long long a, long long b)
{
    a = (a % mod + mod) % mod;
    long long s = 1;
    while (b)
    {
        if (b & 1)
            s = s * a % mod;
        a = a * a % mod;
        b >>= 1;
    }
    return s;
}
vector<long long> fac, inv;
void init(int n)
{
    fac.resize(n + 1);
    inv.resize(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; ++i)
        fac[i] = fac[i - 1] * i % mod;
    inv[n] = power(fac[n], mod - 2);
    for (int i = n; i >= 1; --i)
        inv[i - 1] = inv[i] * i % mod;
}
long long C(int n, int k)
{
    if (k < 0 || n < k)
        return 0;
    return fac[n] * inv[k] % mod * inv[n - k] % mod;
}
long long catalan(int n)
{
    return (C(2 * n, n) - C(2 * n, n + 1) + mod) % mod;
}
int to[1000010], st[500010], cnt[500010];
long long ways(int n)
{
    return n % 2 ? 0 : catalan(n / 2);
}
int main()
{
    int n, m, top = 0;
    cin >> n >> m;
    while (m--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        if ((to[u] && to[u] != v) || (to[v] && to[v] != u))
        {
            cout << "0\n";
            return 0;
        }
        to[u] = v;
        to[v] = u;
    }
    init(n * 2);
    long long ans = 1;
    for (int i = 1; i <= n * 2; ++i)
    {
        if (!to[i])
            ++cnt[top];
        else if (i < to[i])
        {
            st[++top] = i;
            cnt[top] = 0;
        }
        else
        {
            if (st[top] != to[i])
            {
                cout << "0\n";
                return 0;
            }
            ans = ans * ways(cnt[top--]) % mod;
        }
    }
    cout << ans * ways(cnt[0]) % mod << "\n";
}
