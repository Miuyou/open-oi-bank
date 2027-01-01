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
} a[N];
int k;
long long sum;
int t;
bool cmp(edge u, edge v)
{
    int x = u.w + t * u.c, y = v.w + t * v.c;
    if (x != y)
        return x < y;
    return u.c > v.c;
}
int work(int d)
{
    t = d;
    sort(a + 1, a + m + 1, cmp);
    init(n);
    sum = 0;
    int cnt = 0;
    for (int i = 1; i <= m; ++i)
        if (join(a[i].x, a[i].y))
        {
            cnt += a[i].c;
            sum += a[i].w + t * a[i].c;
        }
    return cnt;
}
int main()
{
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= m; ++i)
    {
        auto &e = a[i];
        scanf("%d%d%d%d", &e.x, &e.y, &e.w, &e.c);
    }
    int l = -1000000000, r = 1000000000;
    if (work(l) < k || work(r) > k)
    {
        puts("-1");
        return 0;
    }
    while (l < r)
    {
        int mid = l + (r - l + 1) / 2;
        if (work(mid) >= k)
            l = mid;
        else
            r = mid - 1;
    }
    work(l);
    cout << sum - 1LL * l * k;
}
