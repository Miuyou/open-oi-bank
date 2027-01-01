#include <bits/stdc++.h>
using namespace std;
const int N = 400010, inf = 1000000000;
int tr[N][4], linker[N], len[N], tot = 1, last = 1;
int lo[N], hi[N], l[N], r[N], cnt[N], ord[N], ans[N];
void extend(int c)
{
    int u = ++tot, p = last;
    len[u] = len[p] + 1;
    while (p && !tr[p][c])
    {
        tr[p][c] = u;
        p = linker[p];
    }
    if (!p)
        linker[u] = 1;
    else
    {
        int q = tr[p][c];
        if (len[q] == len[p] + 1)
            linker[u] = q;
        else
        {
            int v = ++tot;
            copy(tr[q], tr[q] + 4, tr[v]);
            len[v] = len[p] + 1;
            linker[v] = linker[q];
            while (p && tr[p][c] == q)
            {
                tr[p][c] = v;
                p = linker[p];
            }
            linker[q] = linker[u] = v;
        }
    }
    last = u;
}
int main()
{
    int n;
    cin >> n;
    fill(lo, lo + N, inf);
    fill(l, l + N, inf);
    for (int i = 1; i <= n; ++i)
    {
        string s;
        cin >> s;
        if (i > 1)
            extend(3);
        for (int j = 0; j < (int)s.size(); ++j)
        {
            extend(s[j] - 'a');
            lo[last] = hi[last] = i;
            l[last] = r[last] = j + 1;
        }
    }
    for (int u = 1; u <= tot; ++u)
        ++cnt[len[u]];
    for (int i = 1; i <= len[last]; ++i)
        cnt[i] += cnt[i - 1];
    for (int u = 1; u <= tot; ++u)
        ord[cnt[len[u]]--] = u;
    for (int i = tot; i >= 2; --i)
    {
        int u = ord[i], v = linker[u];
        if (lo[u] == hi[u])
        {
            int k = min({len[u], l[u], r[u] - l[u]});
            if (k > len[v])
                ans[lo[u]] = max(ans[lo[u]], k);
        }
        lo[v] = min(lo[v], lo[u]);
        hi[v] = max(hi[v], hi[u]);
        l[v] = min(l[v], l[u]);
        r[v] = max(r[v], r[u]);
    }
    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            cout << " ";
        cout << ans[i];
    }
}
