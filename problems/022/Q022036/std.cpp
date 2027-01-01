#include <bits/stdc++.h>
using namespace std;
const int N = 1000010;
int n, m, fa[N], sz[N];
string a[510];
int findRoot(int x)
{
    if (fa[x] == x)
        return x;
    return fa[x] = findRoot(fa[x]);
}
void join(int x, int y)
{
    x = findRoot(x);
    y = findRoot(y);
    if (x == y)
        return;
    if (sz[x] < sz[y])
        swap(x, y);
    fa[y] = x;
    sz[x] += sz[y];
}
void build()
{
    cin >> n >> m;
    for (int i = 0; i < 4 * n * m; ++i)
    {
        fa[i] = i;
        sz[i] = 1;
    }
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        for (int j = 0; j < m; ++j)
        {
            int x = 4 * (i * m + j);
            char c = a[i][j];
            if (c != 'A' && c != 'X')
            {
                join(x, x + 3);
                join(x + 1, x + 2);
            }
            if (c != 'B' && c != 'X')
            {
                join(x, x + 1);
                join(x + 2, x + 3);
            }
            if (i)
                join(x, x - 4 * m + 2);
            if (j)
                join(x + 3, x - 3);
        }
    }
}
int id[4], w[4];
long long mergeLocal(int u, int v)
{
    int x = id[u], y = id[v];
    if (x == y)
        return 0;
    long long gain = 1LL * w[x] * w[y];
    for (int i = 0; i < 4; ++i)
        if (id[i] == y)
            id[i] = x;
    w[x] += w[y];
    return gain;
}
long long gain(int x, char c)
{
    int root[4];
    for (int i = 0; i < 4; ++i)
    {
        root[i] = findRoot(x + i);
        id[i] = i;
        w[i] = sz[root[i]];
        for (int j = 0; j < i; ++j)
            if (root[i] == root[j])
            {
                id[i] = id[j];
                break;
            }
    }
    if (c == 'A')
    {
        long long v = mergeLocal(0, 3);
        return v + mergeLocal(1, 2);
    }
    long long v = mergeLocal(0, 1);
    return v + mergeLocal(2, 3);
}
int main()
{
    build();
    long long base = 0, best = -1;
    int cnt = 0;
    for (int i = 0; i < 4 * n * m; ++i)
        if (fa[i] == i)
        {
            base += 1LL * sz[i] * (sz[i] - 1) / 2;
        }
    for (int i = 0; i < n; ++i)
    {
        for (int j = 0; j < m; ++j)
        {
            for (char c : {'A', 'B'})
                if (a[i][j] == c || a[i][j] == 'X')
                {
                    long long v = base + gain(4 * (i * m + j), c);
                    if (v > best)
                    {
                        best = v;
                        cnt = 1;
                    }
                    else if (v == best)
                        ++cnt;
                }
        }
    }
    cout << best << " " << cnt;
}
