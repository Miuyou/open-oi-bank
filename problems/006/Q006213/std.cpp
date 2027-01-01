#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 998244353;
long long n, w[N], num[N], k;
int m, t, cnt, p[N], id1[N], id2[N];
int id(long long x)
{
    return x <= m ? id1[x] : id2[n / x];
}
void init()
{
    m = sqrt(n);
    for (long long l = 1, r; l <= n; l = r + 1)
    {
        long long x = n / l;
        r = n / x;
        w[++t] = x;
        if (x <= m)
            id1[x] = t;
        else
            id2[n / x] = t;
        num[t] = x - 1;
    }
    for (int i = 2; i <= m; ++i)
    {
        if (num[id(i)] == num[id(i - 1)])
            continue;
        for (int j = 1; j <= t && w[j] >= 1LL * i * i; ++j)
        {
            int u = id(w[j] / i);
            num[j] -= num[u] - cnt;
        }
        p[++cnt] = i;
    }
}
long long get(long long x, int j)
{
    if (x <= 1 || (j && x <= p[j]))
        return 0;
    long long ans = (num[id(x)] - j) % mod * (k + 1) % mod;
    for (int i = j + 1; i <= cnt && 1LL * p[i] * p[i] <= x; ++i)
    {
        long long z = p[i];
        for (int e = 1; z <= x / p[i]; ++e, z *= p[i])
        {
            ans = (ans + (e * k + 1) % mod * get(x / z, i) + (e + 1) * k + 1) % mod;
        }
    }
    return ans;
}
int main()
{
    cin >> n >> k;
    k %= mod;
    init();
    cout << (get(n, 0) + 1) % mod;
}
