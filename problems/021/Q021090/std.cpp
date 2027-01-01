#include <bits/stdc++.h>
using namespace std;
const int N = 50010, M = 230;
int n, len, a[N], f[M][N], g[M][M], c[N], d[M];
void add(int p, int v, int x)
{
    for (int i = p / len + 1; i <= n / len; ++i)
    {
        f[i][v] += x;
        g[i][v / len] += x;
    }
}
void put(int v, int x)
{
    c[v] += x;
    d[v / len] += x;
}
int findans(int l, int r)
{
    int s = 0;
    for (int j = n / len; j >= 0; --j)
    {
        int count = g[r][j] - g[l][j] + d[j];
        if (s + count < j * len)
        {
            s += count;
            continue;
        }
        for (int i = min(n, (j + 1) * len - 1); i >= j * len; --i)
        {
            s += f[r][i] - f[l][i] + c[i];
            if (s >= i)
                return i;
        }
    }
    return 0;
}
int query(int l, int r)
{
    int x = l, y = r;
    while (x < y && x % len)
        put(a[x++], 1);
    while (x < y && y % len)
        put(a[--y], 1);
    int ans = findans(x / len, y / len);
    for (int i = l; i < x; ++i)
        put(a[i], -1);
    for (int i = y; i < r; ++i)
        put(a[i], -1);
    return ans;
}
int main()
{
    int q;
    cin >> n >> q;
    len = sqrt(n);
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        add(i, a[i], 1);
    }
    while (q--)
    {
        int op, l, r;
        cin >> op >> l >> r;
        if (op == 1)
        {
            --l;
            add(l, a[l], -1);
            a[l] = r;
            add(l, a[l], 1);
        }
        else
            cout << query(l - 1, r) << "\n";
    }
}
