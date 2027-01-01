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
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    for (int i = 1; i <= n; ++i)
        for (int x = a[i]; x > 1; x /= lp[x])
            ++cnt[lp[x]];
    for (int i = 1; i <= tot; ++i)
    {
        if (cnt[p[i]] % n)
        {
            cout << -1;
            return 0;
        }
    }
    long long ans = 0;
    for (int j = 1; j <= tot; ++j)
    {
        int d = p[j];
        if (!cnt[d])
            continue;
        int cur = 0;
        for (int i = 1; i <= n; ++i)
        {
            while (a[i] % d == 0)
            {
                a[i] /= d;
                ++cur;
            }
            cur -= cnt[d] / n;
            ans += abs(cur);
        }
    }
    cout << ans;
}
