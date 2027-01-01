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
const int M = 200000 + 10;
int n, a[M], lastPos[N], l[M], cnt[M], num[M];
long long sum[M], ans[M];
void add(int x, int v, int w)
{
    for (; x <= n; x += x & -x)
    {
        cnt[x] += v;
        sum[x] += w;
    }
}
void query(int x, int i, int v)
{
    for (; x; x -= x & -x)
    {
        num[i] += v * cnt[x];
        ans[i] += v * sum[x];
    }
}
int main()
{
    int q, v = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
    }
    sieve(v);
    vector<vector<int>> group(n + 1);
    for (int i = 1; i <= q; ++i)
    {
        int r;
        scanf("%d%d", &l[i], &r);
        group[r].push_back(i);
    }
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            if (lastPos[d])
                add(lastPos[d], -1, -d);
            add(i, 1, d);
            lastPos[d] = i;
            while (x % d == 0)
                x /= d;
        }
        for (int j : group[i])
        {
            query(i, j, 1);
            query(l[j] - 1, j, -1);
        }
    }
    for (int i = 1; i <= q; ++i)
        printf("%d %lld\n", num[i], ans[i]);
}
