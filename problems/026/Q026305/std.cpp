#include <bits/stdc++.h>
using namespace std;
const int N = 400000 + 10;
int nxt[N][3], fa[N], len[N], cnt[N], b[N], ord[N], tot = 1, last = 1;
long long f[N];

void extend(int c)
{
    int p = last, u = ++tot;
    last = u;
    len[u] = len[p] + 1;
    cnt[u] = 1;
    while (p && !nxt[p][c])
    {
        nxt[p][c] = u;
        p = fa[p];
    }
    if (!p)
    {
        fa[u] = 1;
        return;
    }
    int v = nxt[p][c];
    if (len[p] + 1 == len[v])
    {
        fa[u] = v;
        return;
    }
    int z = ++tot;
    len[z] = len[p] + 1;
    fa[z] = fa[v];
    for (int i = 0; i < 3; ++i)
        nxt[z][i] = nxt[v][i];
    while (p && nxt[p][c] == v)
    {
        nxt[p][c] = z;
        p = fa[p];
    }
    fa[v] = fa[u] = z;
}

int main()
{
    string s, ans;
    int t;
    long long k;
    cin >> s >> t >> k;
    for (char c : s)
        extend(c - 'a');
    for (int i = 1; i <= tot; ++i)
        ++b[len[i]];
    for (int i = 1; i <= (int)s.size(); ++i)
        b[i] += b[i - 1];
    for (int i = tot; i >= 1; --i)
        ord[b[len[i]]--] = i;
    for (int i = tot; i > 1; --i)
    {
        int u = ord[i];
        cnt[fa[u]] += cnt[u];
        cnt[u] = max(0, cnt[u] - t + 1);
    }
    cnt[1] = 0;
    for (int i = tot; i >= 1; --i)
    {
        int u = ord[i];
        f[u] = cnt[u];
        for (int v : nxt[u])
            f[u] += f[v];
    }
    if (f[1] < k)
    {
        cout << "-\n";
        return 0;
    }
    int u = 1;
    while (k > cnt[u])
    {
        k -= cnt[u];
        for (int c = 0; c < 3; ++c)
        {
            int v = nxt[u][c];
            if (k > f[v])
                k -= f[v];
            else
            {
                ans += char('a' + c);
                u = v;
                break;
            }
        }
    }
    cout << ans << '\n';
}
