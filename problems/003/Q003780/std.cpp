#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int tr[N][26], fail[N], q[N], tot;
int insert(const string &s)
{
    int x = 0;
    for (char c : s)
    {
        int k = c - 'a';
        if (!tr[x][k])
            tr[x][k] = ++tot;
        x = tr[x][k];
    }
    return x;
}
void build()
{
    int l = 1, r = 0;
    for (int i = 0; i < 26; ++i)
        if (tr[0][i])
            q[++r] = tr[0][i];
    while (l <= r)
    {
        int x = q[l++];
        for (int i = 0; i < 26; ++i)
        {
            int y = tr[x][i];
            if (y)
            {
                fail[y] = tr[fail[x]][i];
                q[++r] = y;
            }
            else
                tr[x][i] = tr[fail[x]][i];
        }
    }
}
struct event
{
    int x, id, c;
};
vector<event> e[500010];
vector<int> v[N];
int l[N], r[N], tim, ed[N], len[N], bit[N], ans[N];
void dfs(int x)
{
    l[x] = ++tim;
    for (int y : v[x])
        dfs(y);
    r[x] = tim;
}
int get(int x)
{
    int sum = 0;
    for (; x; x -= x & -x)
        sum += bit[x];
    return sum;
}
int main()
{
    string s, p;
    int n, m;
    cin >> s >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        cin >> p;
        len[i] = p.size();
        ed[i] = insert(p);
    }
    build();
    for (int i = 1; i <= tot; ++i)
        v[fail[i]].push_back(i);
    dfs(0);
    for (int i = 1; i <= m; ++i)
    {
        int x, a, b;
        scanf("%d%d%d", &x, &a, &b);
        int t = a + len[x] - 2;
        if (t >= b)
            continue;
        e[b].push_back({ed[x], i, 1});
        if (t)
            e[t].push_back({ed[x], i, -1});
    }
    int x = 0;
    for (int i = 1; i <= (int)s.size(); ++i)
    {
        x = tr[x][s[i - 1] - 'a'];
        for (int j = l[x]; j <= tim; j += j & -j)
            bit[j]++;
        for (auto [y, id, c] : e[i])
            ans[id] += c * (get(r[y]) - get(l[y] - 1));
    }
    for (int i = 1; i <= m; ++i)
        printf("%d\n", ans[i]);
}
