#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int n, sa[N], rk[N], tmp[N], id[N], cnt[N], h[N];
string s;
void build()
{
    n = s.size();
    s = " " + s;
    int m = 127;
    for (int i = 1; i <= n; ++i)
        cnt[rk[i] = s[i]]++;
    for (int i = 1; i <= m; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = n; i; --i)
        sa[cnt[rk[i]]--] = i;
    for (int k = 1; k <= n; k *= 2)
    {
        int p = 0;
        for (int i = n - k + 1; i <= n; ++i)
            id[++p] = i;
        for (int i = 1; i <= n; ++i)
            if (sa[i] > k)
                id[++p] = sa[i] - k;
        fill(cnt, cnt + m + 1, 0);
        for (int i = 1; i <= n; ++i)
            cnt[rk[i]]++;
        for (int i = 1; i <= m; ++i)
            cnt[i] += cnt[i - 1];
        for (int i = n; i; --i)
            sa[cnt[rk[id[i]]]--] = id[i];
        p = 0;
        for (int i = 1; i <= n; ++i)
        {
            int x = sa[i], y = sa[i - 1];
            if (i == 1 || rk[x] != rk[y] || (x + k <= n ? rk[x + k] : 0) != (y + k <= n ? rk[y + k] : 0))
                p++;
            tmp[x] = p;
        }
        copy(tmp + 1, tmp + n + 1, rk + 1);
        m = p;
        if (m == n)
            break;
    }
    for (int i = 1, k = 0; i <= n; ++i)
    {
        if (k)
            k--;
        if (rk[i] == 1)
            continue;
        int j = sa[rk[i] - 1];
        while (i + k <= n && j + k <= n && s[i + k] == s[j + k])
            k++;
        h[rk[i]] = k;
    }
}
vector<int> v[N * 2];
int dep[N * 2], pos[N * 2], tot = 1, st[N];
void tree()
{
    s += '#';
    build();
    int top = 1;
    st[1] = 1;
    for (int i = 1; i <= n; ++i)
    {
        while (dep[st[top]] > h[i])
            top--;
        int x = st[top];
        if (dep[x] < h[i])
        {
            int y = ++tot;
            dep[y] = h[i];
            v[y].push_back(v[x].back());
            v[x].back() = y;
            st[++top] = y;
            x = y;
        }
        int z = ++tot;
        dep[z] = n - sa[i] + 1;
        pos[z] = sa[i];
        v[x].push_back(z);
    }
}
int num[N * 2];
void dfs(int x)
{
    if (pos[x])
    {
        num[x] = 1;
        return;
    }
    pos[x] = n;
    for (int y : v[x])
    {
        dfs(y);
        pos[x] = min(pos[x], pos[y]);
        num[x] += num[y];
    }
}
int get(const string &p)
{
    int x = 1, i = 0, m = p.size();
    while (i < m)
    {
        int y = 0;
        for (int t : v[x])
            if (s[pos[t] + i] == p[i])
            {
                y = t;
                break;
            }
        if (!y)
            return 0;
        while (i < m && i < dep[y])
        {
            if (s[pos[y] + i] != p[i])
                return 0;
            i++;
        }
        x = y;
    }
    return x;
}
int main()
{
    int q;
    cin >> s >> q;
    tree();
    dfs(1);
    while (q--)
    {
        string p;
        cin >> p;
        int x = get(p);
        printf("%d %d\n", num[x], pos[x]);
    }
}
