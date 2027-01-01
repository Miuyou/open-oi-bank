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
int a[200010], b[200010];
long long groups(int *v, int n)
{
    long long s = 1;
    for (int i = 1, j; i <= n; i = j)
    {
        for (j = i + 1; j <= n && v[j] == v[i]; ++j)
            ;
        s = s * fac[j - i] % mod;
    }
    return s;
}
int main()
{
    int n;
    cin >> n;
    init(n);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; ++i)
        scanf("%d", &b[i]);
    sort(a + 1, a + n + 1);
    sort(b + 1, b + n + 1, greater<int>());
    long long ans = 0, cnt = groups(a, n) * groups(b, n) % mod;
    for (int i = 1, j; i <= n; i = j)
    {
        for (j = i + 1; j <= n && a[j] == a[i] && b[j] == b[i]; ++j)
            ;
        ans += 1LL * (j - i) * a[i] * b[i];
        cnt = cnt * inv[j - i] % mod;
    }
    cout << ans << " " << cnt << "\n";
}
