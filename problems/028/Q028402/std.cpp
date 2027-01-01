#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int f[18][N], dep[N], h[N], son[N], lg[N];
int a[N], k[N], pos[N], line[2 * N];

void build(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        dep[i] = dep[f[0][i]] + 1;
        lg[i] = lg[i / 2] + 1;
    }
    for (int j = 1; j < 18; ++j)
    {
        for (int i = 1; i <= n; ++i)
            f[j][i] = f[j - 1][f[j - 1][i]];
    }
    for (int i = n; i >= 1; --i)
    {
        h[i] = h[son[i]] + 1;
        int p = f[0][i];
        if (p)
        {
            a[p] += a[i];
            if (h[i] > h[son[p]])
                son[p] = i;
        }
    }
    int len = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (son[f[0][i]] == i)
            continue;
        len += h[i] - 1;
        int y = i;
        for (int j = 0; j < h[i] - 1; ++j)
        {
            y = f[0][y];
            line[len - j] = y;
        }
        for (y = i; y; y = son[y])
        {
            pos[y] = ++len;
            line[len] = y;
        }
    }
}

int ancestor(int x, int t)
{
    if (!t)
        return x;
    int j = lg[t], y = f[j][x];
    return line[pos[y] - (t - (1 << j))];
}

int main()
{
    int n, q, x;
    cin >> n >> q >> x;
    for (int i = 1; i <= n; ++i)
        cin >> f[0][i] >> a[i] >> k[i];
    build(n);
    int best = -1, first = 0;
    long long total = 0;
    for (int r = 1; r <= q; ++r)
    {
        int c = a[x];
        if (k[x])
        {
            int v = ancestor(x, k[x] - 1);
            c = a[f[0][v]] - a[v];
        }
        total += c;
        if (c > best)
        {
            best = c;
            first = r;
        }
        if (++k[x] > dep[x])
            k[x] = 0;
        x = 1 + (x - 1 + c) % n;
    }
    cout << total << " " << best << " " << first << "\n";
}
