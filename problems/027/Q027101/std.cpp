#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int c[N], b[N], k[N], sz[N], son[N], l[N], a[N], tot;
int s[N], t[N], cnt[N][2], ans[N];
vector<int> v[N];

void dfs(int x)
{
    sz[x] = 1;
    l[x] = ++tot;
    a[tot] = x;
    for (int y : v[x])
    {
        dfs(y);
        sz[x] += sz[y];
        if (sz[y] > sz[son[x]])
            son[x] = y;
    }
}

void add(int x, int d)
{
    int u = c[x];
    if (s[u])
        cnt[s[u]][t[u]]--;
    s[u] += d;
    t[u] ^= b[x];
    if (s[u])
        cnt[s[u]][t[u]]++;
}

void change(int x, int d)
{
    for (int i = l[x]; i < l[x] + sz[x]; ++i)
        add(a[i], d);
}

void work(int x, bool keep)
{
    for (int y : v[x])
        if (y != son[x])
            work(y, 0);
    if (son[x])
        work(son[x], 1);
    add(x, 1);
    for (int y : v[x])
        if (y != son[x])
            change(y, 1);
    ans[x] = cnt[k[x]][b[x]];
    if (!keep)
        change(x, -1);
}

int main()
{
    int n;
    cin >> n;
    for (int i = 1, p; i <= n; ++i)
    {
        cin >> p >> c[i] >> b[i] >> k[i];
        if (p)
            v[p].push_back(i);
    }
    dfs(1);
    work(1, 1);
    for (int i = 1; i <= n; ++i)
        cout << ans[i] << " ";
}
