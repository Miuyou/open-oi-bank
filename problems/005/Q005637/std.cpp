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
    int x, y, w, id;
} a[N];
bool cmp(edge x, edge y)
{
    return x.w < y.w;
}
void read()
{
    scanf("%d%d", &n, &m);
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        scanf("%d%d%d", &a[i].x, &a[i].y, &a[i].w);
        a[i].id = i;
    }
    sort(a + 1, a + m + 1, cmp);
}

int q, pos[N], p[N];
bool bad[N];
struct ask
{
    int w, id, x, y;
};
bool order(ask x, ask y)
{
    if (x.w != y.w)
        return x.w < y.w;
    return x.id < y.id;
}
vector<ask> b;
int find(int x)
{
    if (x == p[x])
        return x;
    return p[x] = find(p[x]);
}
int main()
{
    read();
    for (int i = 1; i <= m; ++i)
        pos[a[i].id] = i;
    scanf("%d", &q);
    for (int i = 1; i <= q; ++i)
    {
        int k;
        scanf("%d", &k);
        while (k--)
        {
            int x;
            scanf("%d", &x);
            auto t = a[pos[x]];
            b.push_back({t.w, i, t.x, t.y});
        }
    }
    sort(b.begin(), b.end(), order);
    for (int l = 0, r, j = 1; l < (int)b.size(); l = r)
    {
        int id = b[l].id, w = b[l].w;
        while (j <= m && a[j].w < w)
        {
            join(a[j].x, a[j].y);
            ++j;
        }
        r = l;
        while (r < (int)b.size() && b[r].w == w && b[r].id == id)
        {
            auto &t = b[r++];
            t.x = get(t.x);
            t.y = get(t.y);
            p[t.x] = t.x;
            p[t.y] = t.y;
        }
        for (int i = l; i < r; ++i)
        {
            int x = find(b[i].x), y = find(b[i].y);
            if (x == y)
                bad[id] = 1;
            else
                p[x] = y;
        }
    }
    for (int i = 1; i <= q; ++i)
        puts(bad[i] ? "No" : "Yes");
}
