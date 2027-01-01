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
int a[200010], fa[200010], sz[200010], pos[N];
int findRoot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findRoot(fa[x]);
}
void mergeSet(int x, int y)
{
    x = findRoot(x);
    y = findRoot(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
int main()
{
    int n, v = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        v = max(v, a[i]);
        fa[i] = i;
        sz[i] = 1;
    }
    sieve(v);
    for (int i = 1; i <= n; ++i)
    {
        for (int x = a[i]; x > 1;)
        {
            int d = lp[x];
            if (pos[d])
                mergeSet(i, pos[d]);
            else
                pos[d] = i;
            while (x % d == 0)
                x /= d;
        }
    }
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; ++i)
    {
        int b;
        scanf("%d", &b);
        g[findRoot(i)].push_back(b);
    }
    for (auto &b : g)
        sort(b.rbegin(), b.rend());
    for (int i = 1; i <= n; ++i)
    {
        auto &b = g[findRoot(i)];
        printf("%d%c", b.back(), i == n ? '\n' : ' ');
        b.pop_back();
    }
}
