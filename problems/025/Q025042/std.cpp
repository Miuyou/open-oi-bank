#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
string s;
int n, h, sa[N], rk[N], tmp[N], lcp[N];

bool cmp(int x, int y)
{
    if (rk[x] != rk[y])
        return rk[x] < rk[y];
    return rk[x + h] < rk[y + h];
}

void order()
{
    for (int i = 1; i <= n; ++i)
    {
        sa[i] = i;
        rk[i] = s[i];
    }
    for (h = 1; h <= n; h *= 2)
    {
        sort(sa + 1, sa + n + 1, cmp);
        tmp[sa[1]] = 1;
        for (int i = 2; i <= n; ++i)
            tmp[sa[i]] = tmp[sa[i - 1]] + cmp(sa[i - 1], sa[i]);
        for (int i = 1; i <= n; ++i)
            rk[i] = tmp[i];
        if (rk[sa[n]] == n)
            break;
    }
    for (int i = 1, t = 0; i <= n; ++i)
    {
        if (t)
            --t;
        if (rk[i] == 1)
            continue;
        int j = sa[rk[i] - 1];
        while (i + t <= n && j + t <= n && s[i + t] == s[j + t])
            ++t;
        lcp[rk[i]] = t;
    }
}

vector<int> son[N], edge[N], ask[N];
int dep[N], pos[N], cnt[N], st[N], tot = 1;
int in[N], out[N], w[N], tim;

void build()
{
    int top = 1;
    st[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        while (dep[st[top]] > lcp[i])
            --top;
        int x = st[top];
        if (dep[x] < lcp[i])
        {
            int y = ++tot;
            dep[y] = lcp[i];
            pos[y] = sa[i];
            son[y].push_back(son[x].back());
            son[x].back() = y;
            st[++top] = y;
            x = y;
        }
        int z = ++tot;
        dep[z] = n - sa[i] + 1;
        pos[z] = sa[i];
        cnt[z] = 1;
        son[x].push_back(z);
        st[++top] = z;
    }
}

void dfs(int x)
{
    in[x] = ++tim;
    for (int y : son[x])
    {
        dfs(y);
        cnt[x] += cnt[y];
        w[y] = dep[y] - dep[x];
        edge[cnt[y]].push_back(y);
    }
    out[x] = tim;
}

int match(const string &p)
{
    int x = 1, i = 0, m = p.size();
    while (i < m)
    {
        int y = 0;
        for (int v : son[x])
        {
            if (s[pos[v] + i] == p[i])
            {
                y = v;
                break;
            }
        }
        if (!y)
            return 0;
        while (i < m && i < dep[y])
        {
            if (s[pos[y] + i] != p[i])
                return 0;
            ++i;
        }
        x = y;
    }
    return x;
}

long long bit[N], ans[N];
int to[N], len[N];

void add(int x, int v)
{
    for (; x <= tot; x += x & -x)
        bit[x] += v;
}

long long sum(int x)
{
    long long res = 0;
    for (; x; x -= x & -x)
        res += bit[x];
    return res;
}

int main()
{
    cin >> s;
    n = s.size();
    s = " " + s;
    order();
    build();
    dfs(1);
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        string p;
        int k;
        cin >> p >> k;
        to[i] = match(p);
        len[i] = p.size();
        ask[k].push_back(i);
    }
    for (int k = n; k >= 1; --k)
    {
        for (int v : edge[k])
            add(in[v], w[v]);
        for (int i : ask[k])
        {
            int v = to[i];
            if (cnt[v] >= k)
                ans[i] = sum(out[v]) - sum(in[v]) + dep[v] - len[i];
        }
    }
    for (int i = 1; i <= q; ++i)
        cout << ans[i] << '\n';
}
