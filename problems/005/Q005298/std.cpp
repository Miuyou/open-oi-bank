#include <bits/stdc++.h>
using namespace std;
const int N = 200010, M = N * 31;
int rt[N], tr[M][2], cnt[M], tot;
int add(int x, int k, int v)
{
    int p = ++tot;
    cnt[p] = cnt[x] + 1;
    if (k >= 0)
    {
        int b = v >> k & 1;
        tr[p][b] = add(tr[x][b], k - 1, v);
        tr[p][b ^ 1] = tr[x][b ^ 1];
    }
    return p;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        rt[i] = add(rt[i - 1], 29, x);
    }
    while (q--)
    {
        int l, r, x;
        cin >> l >> r >> x;
        int u = rt[l - 1], v = rt[r], ans = 0;
        for (int i = 29; i >= 0; --i)
        {
            int b = (x >> i & 1) ^ 1;
            if (cnt[tr[v][b]] > cnt[tr[u][b]])
                ans += 1 << i;
            else
                b ^= 1;
            u = tr[u][b];
            v = tr[v][b];
        }
        cout << ans << ' ' << cnt[v] - cnt[u] << '\n';
    }
}
