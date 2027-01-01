#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[N], c[N][2], sz[N];
int build(int l, int r, int p)
{
    if (l > r)
        return 0;
    int x = (l + r) / 2;
    f[x] = p;
    sz[x] = r - l + 1;
    c[x][0] = build(l, x - 1, x);
    c[x][1] = build(x + 1, r, x);
    return x;
}
void rotate(int x)
{
    int y = f[x], z = f[y];
    if (!y)
        return;
    int d = c[y][1] == x, t = c[x][d ^ 1];
    if (z)
        c[z][c[z][1] == y] = x;
    f[x] = z;
    c[y][d] = t;
    if (t)
        f[t] = y;
    c[x][d ^ 1] = y;
    f[y] = x;
    sz[y] = sz[c[y][0]] + sz[c[y][1]] + 1;
    sz[x] = sz[c[x][0]] + sz[c[x][1]] + 1;
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, n, 0);
    while (q--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
            rotate(x);
        else
            printf("%d %d %d %d\n", f[x], c[x][0], c[x][1], sz[x]);
    }
}
