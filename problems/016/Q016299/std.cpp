#include <bits/stdc++.h>
using namespace std;
const int N = 300010, M = 500010;
int ch[N][26], f[N], q[N], cnt[N], l[N], r[N], id[N], len[N], tot;
long long w[M];
int insert(string &s)
{
    int u = 0;
    for (char c : s)
    {
        int x = c - 'a';
        if (!ch[u][x])
            ch[u][x] = ++tot;
        u = ch[u][x];
    }
    return u;
}
int main()
{
    string s;
    cin >> s;
    int n = s.size(), z = 0;
    for (int i = 1; i <= n; ++i)
    {
        cin >> w[i];
        w[i] += w[i - 1];
    }
    for (int i = 1; i < n; ++i)
        if (!z || abs(2 * w[i] - w[n]) < abs(2 * w[z] - w[n]))
            z = i;
    int m;
    cin >> m;
    for (int i = 1; i <= m; ++i)
    {
        string t;
        cin >> t;
        id[i] = insert(t);
        len[i] = t.size();
    }
    int head = 1, tail = 0;
    for (int c = 0; c < 26; ++c)
        if (ch[0][c])
            q[++tail] = ch[0][c];
    while (head <= tail)
    {
        int u = q[head++];
        for (int c = 0; c < 26; ++c)
        {
            int v = ch[u][c];
            if (v)
            {
                f[v] = ch[f[u]][c];
                q[++tail] = v;
            }
            else
                ch[u][c] = ch[f[u]][c];
        }
    }
    int p = 0;
    for (int i = 1; i <= n; ++i)
    {
        p = ch[p][s[i - 1] - 'a'];
        ++cnt[p];
        if (!l[p])
            l[p] = i;
        r[p] = i;
    }
    for (int i = tail; i >= 1; --i)
    {
        int u = q[i], v = f[u];
        if (!cnt[u])
            continue;
        cnt[v] += cnt[u];
        if (!l[v] || l[u] < l[v])
            l[v] = l[u];
        r[v] = max(r[v], r[u]);
    }
    for (int i = 1; i <= m; ++i)
    {
        int u = id[i], a = l[u], b = r[u] - len[i];
        if (cnt[u] < 2 || a > b)
            cout << "0 0\n";
        else
            cout << b - a + 1 << " " << min(b, max(a, z)) << "\n";
    }
}
