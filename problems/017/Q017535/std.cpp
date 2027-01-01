#include <bits/stdc++.h>
using namespace std;
const int N = 30, M = 531450;
struct node
{
    long long d, v, c;
} a[M];
int n, x[N], y[N], p[N], q[N], tot;
long long ans = -1, cnt;
void dfs(int i, int r, long long d, long long v, bool save)
{
    if (i <= r)
    {
        dfs(i + 1, r, d, v, save);
        dfs(i + 1, r, d + x[i], v + p[i], save);
        dfs(i + 1, r, d - y[i], v + q[i], save);
        return;
    }
    if (save)
    {
        a[++tot] = {d, v, 1};
        return;
    }
    int l = 1, h = tot + 1;
    while (l < h)
    {
        int m = (l + h) / 2;
        if (a[m].d >= -d)
            h = m;
        else
            l = m + 1;
    }
    if (l > tot || a[l].d != -d)
        return;
    v += a[l].v;
    if (v > ans)
    {
        ans = v;
        cnt = a[l].c;
    }
    else if (v == ans)
        cnt += a[l].c;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> x[i] >> y[i] >> p[i] >> q[i];
    dfs(1, n / 2, 0, 0, 1);
    sort(a + 1, a + tot + 1, [](node u, node w)
         {
        if(u.d!=w.d)return u.d<w.d;
        return u.v>w.v; });
    int k = 0;
    for (int i = 1; i <= tot;)
    {
        int j = i;
        long long c = 0;
        while (j <= tot && a[j].d == a[i].d)
        {
            c += a[j].v == a[i].v;
            ++j;
        }
        a[++k] = {a[i].d, a[i].v, c};
        i = j;
    }
    tot = k;
    dfs(n / 2 + 1, n, 0, 0, 0);
    cout << ans << " " << cnt;
}
