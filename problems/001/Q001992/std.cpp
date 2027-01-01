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
int a[200010], cnt[N];
int main()
{
    int n, k, m, v = 0;
    cin >> n >> k >> m;
    for (int i = 1; i <= n + k; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    for (int i = 1; i <= n + k; ++i)
        for (int x = a[i]; x > 1; x /= lp[x])
            cnt[lp[x]] += i <= n ? 1 : -1;
    int u = 1 % m, w = 1 % m;
    for (int i = 1; i <= tot; ++i)
    {
        int d = p[i];
        for (int j = 0; j < cnt[d]; ++j)
            u = 1LL * u * d % m;
        for (int j = 0; j > cnt[d]; --j)
            w = 1LL * w * d % m;
    }
    cout << u << ' ' << w;
}
