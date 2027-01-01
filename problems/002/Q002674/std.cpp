#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int f[N], c[N][2], cnt;
int build(int l, int r, int p)
{
    if (l > r)
        return 0;
    int x = (l + r) / 2;
    f[x] = p;
    c[x][0] = build(l, x - 1, x);
    c[x][1] = build(x + 1, r, x);
    return x;
}
void rotate(int x)
{
    int y = f[x], z = f[y];
    int d = c[y][1] == x, t = c[x][d ^ 1];
    if (z)
        c[z][c[z][1] == y] = x;
    f[x] = z;
    c[y][d] = t;
    if (t)
        f[t] = y;
    c[x][d ^ 1] = y;
    f[y] = x;
    cnt++;
}
void splay(int x)
{
    while (f[x])
    {
        int y = f[x], z = f[y];
        if (z)
        {
            if ((c[y][1] == x) == (c[z][1] == y))
                rotate(y);
            else
                rotate(x);
        }
        rotate(x);
    }
}
int main()
{
    int n, q;
    cin >> n >> q;
    build(1, n, 0);
    while (q--)
    {
        int x;
        scanf("%d", &x);
        cnt = 0;
        splay(x);
        printf("%d %d %d\n", cnt, c[x][0], c[x][1]);
    }
}
