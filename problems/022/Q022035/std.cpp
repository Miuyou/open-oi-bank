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
int main()
{
    build();
    int cnt = 0, best = 0;
    for (int i = 0; i < 4 * n * m; ++i)
        if (fa[i] == i)
        {
            ++cnt;
            best = max(best, sz[i]);
        }
    cout << cnt << " " << best;
}
