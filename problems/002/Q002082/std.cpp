#include <bits/stdc++.h>
using namespace std;
const int N = 600 + 10;
const int MOD = 1000000007;
int m;
struct Table
{
    int f[N];
} a, ans;
Table join(const Table &x, const Table &y)
{
    Table v = {};
    for (int i = 0; i < m; ++i)
        for (int j = 0; j < m; ++j)
        {
            int k = i + j;
            if (k >= m)
                k -= m;
            v.f[k] = (v.f[k] + 1LL * x.f[i] * y.f[j]) % MOD;
        }
    return v;
}
int main()
{
    int n;
    long long k;
    scanf("%d%lld%d", &n, &k, &m);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++a.f[(x % m + m) % m];
    }
    ans.f[0] = 1;
    while (k)
    {
        if (k & 1)
            ans = join(ans, a);
        a = join(a, a);
        k >>= 1;
    }
    for (int i = 0; i < m; ++i)
        printf("%d%c", ans.f[i], i == m - 1 ? '\n' : ' ');
}
