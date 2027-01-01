#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, l[N], r[N], d[N], tot;
char a[N];
vector<int> v[N], id[N], s[N];
void dfs(int x, int f)
{
    int h = d[x];
    l[x] = ++tot;
    id[h].push_back(tot);
    if (s[h].empty())
        s[h].push_back(0);
    s[h].push_back(s[h].back() ^ (1 << (a[x] - 'a')));
    for (int y : v[x])
        if (y != f)
        {
            d[y] = h + 1;
            dfs(y, x);
        }
    r[x] = tot;
}
int main()
{
    scanf("%d%d%s", &n, &q, a + 1);
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        v[x].push_back(y);
        v[y].push_back(x);
    }
    dfs(1, 0);
    while (q--)
    {
        int x, h;
        scanf("%d%d", &x, &h);
        h += d[x];
        if (h >= n || id[h].empty())
        {
            puts("0");
            continue;
        }
        auto &p = id[h];
        int u = lower_bound(p.begin(), p.end(), l[x]) - p.begin();
        int w = upper_bound(p.begin(), p.end(), r[x]) - p.begin();
        printf("%d\n", __builtin_popcount(s[h][u] ^ s[h][w]) / 2);
    }
}
