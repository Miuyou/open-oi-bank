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
int a[200010], need[N], cnt[N], f[30];
int main()
{
    int n, d;
    cin >> n >> d;
    int v = d;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    int k = 0, totNeed = 0;
    for (int x = d; x > 1; x /= lp[x])
    {
        int t = lp[x];
        if (!need[t])
            f[++k] = t;
        ++need[t];
        ++totNeed;
    }
    int miss = totNeed, ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1; x /= lp[x])
        {
            int t = lp[x];
            if (cnt[t] < need[t])
            {
                ++cnt[t];
                --miss;
            }
        }
        if (!miss)
        {
            ++ans;
            miss = totNeed;
            for (int j = 1; j <= k; ++j)
                cnt[f[j]] = 0;
        }
    }
    cout << ans;
}
