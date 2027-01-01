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
int a[100010], l[100010], r[100010], x[100010];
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
        scanf("%d%d%d", &l[i], &r[i], &x[i]);
        v = max(v, x[i]);
    }
    sieve(v);
    vector<vector<int>> pos(v + 1);
    for (int i = 1; i <= n; ++i)
        for (int y = a[i]; y > 1; y /= lp[y])
            pos[lp[y]].push_back(i);
    for (int i = 1; i <= q; ++i)
    {
        int ans = INT_MAX;
        for (int y = x[i]; y > 1;)
        {
            int d = lp[y], e = 0;
            while (y % d == 0)
            {
                y /= d;
                ++e;
            }
            auto &b = pos[d];
            int c = upper_bound(b.begin(), b.end(), r[i]) - lower_bound(b.begin(), b.end(), l[i]);
            ans = min(ans, c / e);
        }
        printf("%d\n", ans);
    }
}
