#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], ch[N][2];
bool isRoot(int x)
{
    int y = fa[x];
    return ch[y][0] != x && ch[y][1] != x;
}
void rotate(int x)
{
    int y = fa[x], z = fa[y];
    int d = ch[y][1] == x, t = ch[x][d ^ 1];
    if (!isRoot(y))
        ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[y][d] = t;
    if (t)
        fa[t] = y;
    ch[x][d ^ 1] = y;
    fa[y] = x;
}
void splay(int x)
{
    while (!isRoot(x))
    {
        int y = fa[x], z = fa[y];
        if (!isRoot(y))
        {
            if ((ch[y][1] == x) == (ch[z][1] == y))
                rotate(y);
            else
                rotate(x);
        }
        rotate(x);
    }
}
int access(int x)
{
    int v = 0;
    for (int u = x; u; u = fa[u])
    {
        splay(u);
        ch[u][1] = v;
        v = u;
    }
    splay(x);
    return v;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
        scanf("%d", &fa[i]);
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        access(x);
        if (op == 1)
        {
            int t = ch[x][0];
            ch[x][0] = 0;
            fa[t] = 0;
            fa[x] = y;
        }
        else
            printf("%d\n", access(y));
    }
}
