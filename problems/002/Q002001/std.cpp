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
int a[200010], x[200010], cap[N];
int main()
{
    int n, q, v = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    for (int i = 1; i <= q; ++i)
    {
        scanf("%d", &x[i]);
        v = max(v, x[i]);
    }
    sieve(v);
    for (int i = 1; i <= tot; ++i)
        for (long long d = p[i]; d <= v; d *= p[i])
            ++cap[p[i]];
    vector<vector<int>> pos(v + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int y = a[i]; y > 1; y /= lp[y])
        {
            int d = lp[y];
            if ((int)pos[d].size() < cap[d])
                pos[d].push_back(i);
        }
    }
    for (int i = 1; i <= q; ++i)
    {
        int ans = 0;
        for (int y = x[i]; y > 1;)
        {
            int d = lp[y], e = 0;
            while (y % d == 0)
            {
                y /= d;
                ++e;
            }
            if ((int)pos[d].size() < e)
            {
                ans = -1;
                break;
            }
            ans = max(ans, pos[d][e - 1]);
        }
        printf("%d\n", ans);
    }
}
