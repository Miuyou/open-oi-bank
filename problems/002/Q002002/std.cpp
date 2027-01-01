#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int a[200010], w[200010], f[30];
long long best[N];
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i], &w[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    long long ans = LLONG_MIN;
    for (int i = 1; i <= n; ++i)
    {
        int k = 0;
        long long cur = 0;
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            f[++k] = d;
            cur = max(cur, best[d]);
            while (x % d == 0)
                x /= d;
        }
        cur += w[i];
        ans = max(ans, cur);
        for (int j = 1; j <= k; ++j)
            best[f[j]] = max(best[f[j]], cur);
    }
    cout << ans;
}
