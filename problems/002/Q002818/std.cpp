#include <bits/stdc++.h>
using namespace std;
const int N = 1000 + 10;
const int M = 5000 + 10;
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
int main()
{
    int n, m, ans = INT_MAX;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &e[i].x, &e[i].y, &e[i].w);
    }
    sort(e + 1, e + m + 1);
    for (int i = 1; i <= m; ++i)
    {
        if (i > 1 && e[i].w == e[i - 1].w)
            continue;
        init(n);
        int cnt = n;
        for (int j = i; j <= m; ++j)
        {
            if (!merge(e[j].x, e[j].y))
                continue;
            cnt--;
            if (cnt == 1)
            {
                ans = min(ans, e[j].w - e[i].w);
                break;
            }
        }
        if (cnt != 1)
            break;
    }
    cout << (ans == INT_MAX ? -1 : ans);
}
