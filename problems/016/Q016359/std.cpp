#include <bits/stdc++.h>
using namespace std;
const int N = 200010, B = 30;
int tr[N * (B + 1)][2], last[N * (B + 1)], root[N], tot;
int l[N], r[N], x[N], k[N], t[N];
int insert(int p, int h, int v, int id)
{
    int u = ++tot;
    last[u] = id;
    if (h < 0)
        return u;
    int b = (v >> h) & 1;
    tr[u][b ^ 1] = tr[p][b ^ 1];
    tr[u][b] = insert(tr[p][b], h - 1, v, id);
    return u;
}
int query(int p, int v, int lim)
{
    int ans = 0;
    for (int i = B - 1; i >= 0 && p; --i)
    {
        int b = (v >> i) & 1;
        if (lim >> i & 1)
        {
            ans = max(ans, last[tr[p][b]]);
            b ^= 1;
        }
        p = tr[p][b];
    }
    return max(ans, last[p]);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int v;
        cin >> v;
        root[i] = insert(root[i - 1], B - 1, v, i);
    }
    while (q--)
    {
        int m;
        cin >> m;
        for (int i = 1; i <= m; ++i)
            cin >> l[i] >> r[i] >> x[i] >> k[i];
        t[m + 1] = n + 1;
        bool ok = 1;
        for (int i = m; i; --i)
        {
            int u = min(r[i], t[i + 1] - 1);
            t[i] = query(root[u], x[i], k[i]);
            if (t[i] < l[i])
            {
                ok = 0;
                break;
            }
        }
        if (!ok)
            cout << "-1\n";
        else
            for (int i = 1; i <= m; ++i)
                cout << t[i] << (i == m ? "\n" : " ");
    }
}
