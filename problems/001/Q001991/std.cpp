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
int a[200010], diff[N], pos, neg, ans[5];
void add(int d, int v)
{
    pos -= diff[d] > 0;
    neg -= diff[d] < 0;
    diff[d] += v;
    pos += diff[d] > 0;
    neg += diff[d] < 0;
}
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
            add(lp[x], -1);
    for (int i = 1; i < n; ++i)
    {
        for (int x = a[i]; x > 1; x /= lp[x])
            add(lp[x], 2);
        if (pos && neg)
            ++ans[4];
        else if (neg)
            ++ans[1];
        else if (pos)
            ++ans[2];
        else
            ++ans[3];
    }
    cout << ans[1] << ' ' << ans[2] << ' ' << ans[3] << ' ' << ans[4];
}
