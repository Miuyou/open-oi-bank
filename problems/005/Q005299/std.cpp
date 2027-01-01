#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 31;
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
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        rt[i] = add(rt[i - 1], 29, x);
    }
    while (q--)
    {
        int l, r, x, k;
        cin >> l >> r >> x >> k;
        int p = rt[l - 1], u = rt[r], ans = 0;
        for (int i = 29; i >= 0; --i)
        {
            int b = x >> i & 1, d = cnt[tr[u][b]] - cnt[tr[p][b]];
            if (k > d)
            {
                k -= d;
                b ^= 1;
                ans += 1 << i;
            }
            p = tr[p][b];
            u = tr[u][b];
        }
        cout << ans << '\n';
    }
}
