#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, m, fa[N], sz[N];
int get(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = get(fa[x]);
}
bool join(int x, int y)
{
    x = get(x);
    y = get(y);
    if (x == y)
        return false;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
    return true;
}
void init(int len)
{
    for (int i = 1; i <= len; ++i)
        fa[i] = i, sz[i] = 1;
}

struct edge
{
    int x, y, w, c;
};
bool cmp(edge a, edge b)
{
    return a.w < b.w;
}
vector<edge> e;
int main()
{
    scanf("%d%d", &n, &m);
    for (int j = 1; j <= 2; ++j)
        for (int i = 1; i <= n; ++i)
        {
            int w;
            scanf("%d", &w);
            e.push_back({i, n + j, w, j});
        }
    while (m--)
    {
        int x, y, w;
        scanf("%d%d%d", &x, &y, &w);
        e.push_back({x, y, w, 0});
    }
    sort(e.begin(), e.end(), cmp);
    long long ans = 1LL << 60;
    for (int mask = 0; mask < 4; ++mask)
    {
        init(n + 2);
        int cnt = n - 1 + __builtin_popcount(mask);
        long long sum = 0;
        for (auto t : e)
            if (!t.c || (mask & t.c))
                if (join(t.x, t.y))
                {
                    sum += t.w;
                    --cnt;
                }
        if (!cnt)
            ans = min(ans, sum);
    }
    cout << ans;
}
