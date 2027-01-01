#include <bits/stdc++.h>
using namespace std;
const int N = 100010, M = N * 22;
int rt[N], ls[M], rs[M], tot;
long long s[M];
int add(int x, int l, int r, int i, int d)
{
    int p = ++tot;
    s[p] = s[x] + d;
    if (l < r)
    {
        int m = (l + r) / 2;
        ls[p] = i <= m ? add(ls[x], l, m, i, d) : ls[x];
        rs[p] = i > m ? add(rs[x], m + 1, r, i, d) : rs[x];
    }
    return p;
}
long long get(int u, int v, int l, int r, long long k)
{
    if (r <= k)
        return s[v] - s[u];
    if (l > k)
        return 0;
    int m = (l + r) / 2;
    return get(ls[u], ls[v], l, m, k) + get(rs[u], rs[v], m + 1, r, k);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        rt[i] = add(rt[i - 1], 1, 1000000, x, x);
    }
    while (q--)
    {
        int l, r;
        cin >> l >> r;
        long long k = 0;
        while (1)
        {
            long long z = get(rt[l - 1], rt[r], 1, 1000000, k + 1);
            if (z == k)
                break;
            k = z;
        }
        cout << k + 1 << '\n';
    }
}
