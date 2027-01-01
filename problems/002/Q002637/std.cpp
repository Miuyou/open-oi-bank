#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
int f[N], sz[N], c[N];
int find(int x)
{
    if (f[x] == x)
        return x;
    return f[x] = find(f[x]);
}
void merge(int x, int y)
{
    if (!f[y])
        return;
    x = find(x);
    y = find(y);
    if (sz[x] < sz[y])
        swap(x, y);
    if (x != y)
    {
        f[y] = x;
        sz[x] += sz[y];
        c[x] += c[y];
    }
    c[x] -= 2;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    while (q--)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        int p = (x - 1) * m + y;
        if (!f[p])
        {
            f[p] = p;
            sz[p] = 1;
            c[p] = 4;
            if (x > 1)
                merge(p, p - m);
            if (x < n)
                merge(p, p + m);
            if (y > 1)
                merge(p, p - 1);
            if (y < m)
                merge(p, p + 1);
        }
        p = find(p);
        printf("%d %d\n", sz[p], c[p]);
    }
}
