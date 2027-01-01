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
int a[200010], ans[200010], pos[N];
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
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            ans[i] = max(ans[i], pos[d]);
            pos[d] = i;
            while (x % d == 0)
                x /= d;
        }
    }
    fill(pos + 1, pos + v + 1, 0);
    for (int i = n; i; --i)
    {
        int j = n + 1;
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            if (pos[d])
                j = min(j, pos[d]);
            pos[d] = i;
            while (x % d == 0)
                x /= d;
        }
        if (j <= n && (!ans[i] || j - i < i - ans[i]))
            ans[i] = j;
    }
    for (int i = 1; i <= n; ++i)
        printf("%d%c", ans[i], i == n ? '\n' : ' ');
}
