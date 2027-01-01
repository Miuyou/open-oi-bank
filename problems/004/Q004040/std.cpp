#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int fa[N], ch[N][2], st[N];
bool rev[N];
struct Info
{
    int mn, mx, forward, backward;
} tr[N];
int price[N];
Info join(Info a, Info b)
{
    Info c;
    c.mn = min(a.mn, b.mn);
    c.mx = max(a.mx, b.mx);
    c.forward = max({a.forward, b.forward, b.mx - a.mn});
    c.backward = max({a.backward, b.backward, a.mx - b.mn});
    return c;
}
bool isRoot(int x)
{
    int y = fa[x];
    return ch[y][0] != x && ch[y][1] != x;
}
void up(int x)
{
    tr[x] = {price[x], price[x], 0, 0};
    if (ch[x][0])
        tr[x] = join(tr[ch[x][0]], tr[x]);
    if (ch[x][1])
        tr[x] = join(tr[x], tr[ch[x][1]]);
}
void flip(int x)
{
    if (!x)
        return;
    swap(ch[x][0], ch[x][1]);
    rev[x] ^= 1;
    swap(tr[x].forward, tr[x].backward);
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
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &price[i]);
        up(i);
    }
    for (int i = 1; i < n; ++i)
    {
        int x, y;
        scanf("%d%d", &x, &y);
        link(x, y);
    }
    while (q--)
    {
        int op, x, y;
        scanf("%d%d%d", &op, &x, &y);
        if (op == 1)
        {
            int u, v;
            scanf("%d%d", &u, &v);
            cut(x, y);
            link(u, v);
        }
        else if (op == 2)
        {
            access(x);
            price[x] = y;
            up(x);
        }
        else
        {
            expose(x, y);
            printf("%d\n", tr[y].forward);
        }
    }
}
