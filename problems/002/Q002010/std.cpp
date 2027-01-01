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
int a[200010], w[200010], id[200010];
long long best[200010];
int main()
{
    int n, q, v = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d%d", &a[i], &w[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    vector<vector<int>> g(v + 1);
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            g[d].push_back(w[i]);
            while (x % d == 0)
                x /= d;
        }
    }
    for (int i = 1; i <= tot; ++i)
    {
        int d = p[i];
        auto &b = g[d];
        sort(b.begin(), b.end());
        long long sum = 0;
        for (int k = 1; k <= (int)b.size(); ++k)
        {
            sum += b[k - 1];
            if (!id[k] || sum < best[k])
            {
                best[k] = sum;
                id[k] = d;
            }
        }
    }
    while (q--)
    {
        int k;
        scanf("%d", &k);
        if (!id[k])
            puts("-1 -1");
        else
            printf("%lld %d\n", best[k], id[k]);
    }
}
