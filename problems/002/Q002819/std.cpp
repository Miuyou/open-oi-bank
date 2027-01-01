#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
const int M = 300000 + 10;
struct edge
{
    int x, y, w;
    bool operator<(const edge &t) const
    {
        return w < t.w;
    }
};
edge e[M];
int fa[N], sz[N];
void init(int n)
{
    for (int i = 1; i <= n; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
}
int find(int x)
{
    if (x == fa[x])
        return x;
    return fa[x] = find(fa[x]);
}
bool merge(int x, int y)
{
    x = find(x);
    y = find(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
bool leaf[N];
int low[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    init(n);
    for (int i = 1; i <= k; ++i)
    {
        int x;
        cin >> x;
        leaf[x] = true;
    }
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    }
    sort(e + 1, e + m + 1);
    if (n == k)
    {
        cout << (n == 2 && m ? e[1].w : -1);
        return 0;
    }
    int cnt = 0;
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        int x = e[i].x, y = e[i].y;
        if (leaf[x] && leaf[y])
            continue;
        if (leaf[y])
            swap(x, y);
        if (leaf[x])
        {
            if (!low[x])
                low[x] = e[i].w;
        }
        else if (merge(x, y))
        {
            cnt++;
            ans += e[i].w;
        }
    }
    for (int i = 1; i <= n; ++i)
    {
        if (leaf[i] && low[i])
        {
            cnt++;
            ans += low[i];
        }
    }
    cout << (cnt == n - 1 ? ans : -1);
}
