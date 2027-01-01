#include <bits/stdc++.h>
using namespace std;
const int N = 400005, mod = 1000000007;
int n, k, par, tot = 1, last = 1, ch[N][3], lnk[N], len[N], occ[N], cnt[N], ord[N];
long long f[N][2], g[N][2], h[N][2];
char s[200005];
void extend(int c)
{
    int u = ++tot, p = last;
    len[u] = len[p] + 1;
    occ[u] = 1;
    last = u;
    while (p && !ch[p][c])
    {
        ch[p][c] = u;
        p = lnk[p];
    }
    if (!p)
    {
        lnk[u] = 1;
        return;
    }
    int q = ch[p][c];
    if (len[p] + 1 == len[q])
    {
        lnk[u] = q;
        return;
    }
    int v = ++tot;
    len[v] = len[p] + 1;
    lnk[v] = lnk[q];
    memcpy(ch[v], ch[q], sizeof ch[v]);
    while (p && ch[p][c] == q)
    {
        ch[p][c] = v;
        p = lnk[p];
    }
    lnk[q] = lnk[u] = v;
}
int main()
{
    cin >> n >> k >> par >> s;
    for (int i = 0; i < n; ++i)
        extend(s[i] - 'a');
    for (int i = 1; i <= tot; ++i)
        cnt[len[i]]++;
    for (int i = 1; i <= n; ++i)
        cnt[i] += cnt[i - 1];
    for (int i = 1; i <= tot; ++i)
        ord[--cnt[len[i]]] = i;
    for (int i = tot - 1; i > 0; --i)
    {
        int u = ord[i];
        occ[lnk[u]] += occ[u];
    }
    f[1][0] = 1;
    long long ans = 0;
    for (int i = 0; i < tot; ++i)
    {
        int u = ord[i];
        if (u != 1 && occ[u] >= k)
            ans = (ans + h[u][par]) % mod;
        for (int c = 0; c < 3; ++c)
            if (ch[u][c])
            {
                int v = ch[u][c];
                for (int b = 0; b < 2; ++b)
                {
                    int d = b ^ (c == 0);
                    f[v][d] = (f[v][d] + f[u][b]) % mod;
                    g[v][d] = (g[v][d] + g[u][b] + f[u][b]) % mod;
                    h[v][d] = (h[v][d] + h[u][b] + 2 * g[u][b] + f[u][b]) % mod;
                }
            }
    }
    cout << ans << '\n';
}
