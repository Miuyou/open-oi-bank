#include <bits/stdc++.h>
using namespace std;
const int N = 300000 + 10;
int fa[N], ch[N][2], st[N];
bool rev[N];
struct Info
{
    int mx = -1, cnt = 0;
} val[N], tr[N];
int a[N], b[N];
Info join(Info x, Info y)
{
    if (x.mx != y.mx)
        return x.mx > y.mx ? x : y;
    return {x.mx, x.cnt + y.cnt};
}
bool isRoot(int x)
{
    int y = fa[x];
    return ch[y][0] != x && ch[y][1] != x;
}
void up(int x)
{
    tr[x] = join(join(tr[ch[x][0]], val[x]), tr[ch[x][1]]);
}
void flip(int x)
{
    if (!x)
        return;
    swap(ch[x][0], ch[x][1]);
    rev[x] ^= 1;
}
void down(int x)
{
    if (!rev[x])
        return;
    flip(ch[x][0]);
    flip(ch[x][1]);
    rev[x] = false;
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
    up(y);
    up(x);
}
void splay(int x)
{
    int top = 0, u = x;
    st[++top] = u;
    while (!isRoot(u))
    {
        u = fa[u];
        st[++top] = u;
    }
    while (top)
        down(st[top--]);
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
void access(int x)
{
    int v = 0;
    for (int u = x; u; u = fa[u])
    {
        splay(u);
        ch[u][1] = v;
        up(u);
        v = u;
    }
    splay(x);
}
void makeRoot(int x)
{
    access(x);
    flip(x);
}
void expose(int x, int y)
{
    makeRoot(x);
    access(y);
}
void link(int x, int y)
{
    makeRoot(x);
    fa[x] = y;
}
void cut(int x, int y)
{
    expose(x, y);
    ch[y][0] = 0;
    fa[x] = 0;
    up(y);
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
        {
            int y, w, u = n + i;
            scanf("%d%d", &y, &w);
            val[u] = tr[u] = {w, 1};
            a[i] = x;
            b[i] = y;
            link(x, u);
            link(y, u);
        }
        else if (op == 2)
        {
            cut(a[x], n + x);
            cut(b[x], n + x);
        }
        else if (op == 3)
        {
            int w;
            scanf("%d", &w);
            access(n + x);
            val[n + x] = {w, 1};
            up(n + x);
        }
        else
        {
            int y;
            scanf("%d", &y);
            if (x == y)
                printf("0 0\n");
            else
            {
                expose(x, y);
                printf("%d %d\n", tr[y].mx, tr[y].cnt);
            }
        }
    }
}
