#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
vector<int> v[N];
long long s[N], a[N], b[N];
int fa[N], from[N];
void dfs(int x, int p)
{
    fa[x] = p;
    for (int y : v[x])
    {
        if (y == p)
            continue;
        dfs(y, x);
        s[x] += s[y];
    }
}
long long branch(int x, int y)
{
    if (y == fa[x])
        return s[1] - s[x];
    return s[y];
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &s[i]);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    for (int x = 1; x <= n; ++x)
    {
        for (int y : v[x])
        {
            long long w = branch(x, y);
            if (w > a[x])
            {
                b[x] = a[x];
                a[x] = w;
                from[x] = y;
            }
            else
                b[x] = max(b[x], w);
        }
    }
    while (q--)
    {
        int x, y;
        long long k;
        scanf("%d%d%lld", &x, &y, &k);
        long long c = from[x] == y ? b[x] : a[x];
        long long l = max(0LL, 2 * c - s[1]);
        if (x != y)
            k = min(k, s[1] - 2 * branch(x, y));
        if (l > k)
            puts("-1 -1");
        else
            printf("%lld %lld\n", l, k);
    }
}
