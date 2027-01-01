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

struct group
{
    int w;
    vector<int> a;
} g[N];
bool cmp(const group &x, const group &y)
{
    return x.w < y.w;
}
int main()
{
    scanf("%d%d", &n, &m);
    init(n);
    for (int i = 1; i <= m; ++i)
    {
        int k;
        scanf("%d%d", &g[i].w, &k);
        g[i].a.resize(k);
        for (int &x : g[i].a)
            scanf("%d", &x);
    }
    sort(g + 1, g + m + 1, cmp);
    long long ans = 0;
    int cnt = n;
    for (int i = 1; i <= m; ++i)
        for (int x : g[i].a)
            if (join(x, g[i].a[0]))
            {
                ans += g[i].w;
                --cnt;
            }
    cout << (cnt == 1 ? ans : -1);
}
