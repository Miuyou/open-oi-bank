#include <bits/stdc++.h>
using namespace std;
const int N = 200010, K = 19;
int rt[100010][K], son[N], nxt[N], tot;
long long a[N];
int join(int x, int y)
{
    if (a[x] > a[y])
        swap(x, y);
    a[y] -= a[x];
    nxt[y] = son[x];
    son[x] = y;
    return x;
}
void put(int x, int k, int t)
{
    while (rt[x][k])
    {
        t = join(t, rt[x][k]);
        rt[x][k] = 0;
        ++k;
    }
    rt[x][k] = t;
}
void insert(int x, int v)
{
    a[++tot] = v;
    put(x, 0, tot);
}
void pop(int x)
{
    int p = -1;
    for (int i = 0; i < K; ++i)
        if (rt[x][i] && (p < 0 || a[rt[x][i]] < a[rt[x][p]]))
            p = i;
    if (p < 0)
    {
        puts("-1");
        return;
    }
    int u = rt[x][p];
    rt[x][p] = 0;
    printf("%lld\n", a[u]);
    for (int v = son[u]; v;)
    {
        int t = nxt[v];
        nxt[v] = 0;
        a[v] += a[u];
        put(x, --p, v);
        v = t;
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        insert(i, x);
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x;
        if (t != 4)
            cin >> y;
        if (t == 1)
        {
            for (int i = 0; i < K; ++i)
                if (rt[y][i])
                {
                    put(x, i, rt[y][i]);
                    rt[y][i] = 0;
                }
        }
        else if (t == 2)
            insert(x, y);
        else if (t == 3)
        {
            for (int i = 0; i < K; ++i)
                if (rt[x][i])
                    a[rt[x][i]] += y;
        }
        else
            pop(x);
    }
}
