#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
int fa[N], ch[N][2], st[N];
bool rev[N];
struct Info
{
    int z, o;
    long long p;
} a[N];
int w[N];
bool chg[N];
Info join(Info l, Info r)
{
    return {l.z + r.z, l.o + r.o, l.p + r.p + 1LL * l.o * r.z};
}
void toggle(int x)
{
    if (!x)
        return;
    a[x].p = 1LL * a[x].z * a[x].o - a[x].p;
    swap(a[x].z, a[x].o);
    w[x] ^= 1;
    chg[x] ^= 1;
}
bool isRoot(int x)
{
    int y = fa[x];
    return ch[y][0] != x && ch[y][1] != x;
}
void up(int x)
{
    Info mid = {1 - w[x], w[x], 0};
    a[x] = join(join(a[ch[x][0]], mid), a[ch[x][1]]);
}
void flip(int x)
{
    if (!x)
        return;
    swap(ch[x][0], ch[x][1]);
    rev[x] ^= 1;
    a[x].p = 1LL * a[x].z * a[x].o - a[x].p;
}
void down(int x)
{
    if (chg[x])
    {
        toggle(ch[x][0]);
        toggle(ch[x][1]);
        chg[x] = false;
    }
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
    long long s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &w[i]);
        up(i);
    }
    while (q--)
    {
        int op, b, c;
        scanf("%d%d%d", &op, &b, &c);
        int x = (b + s) % n + 1, y = (c + s) % n + 1;
        if (op == 1)
            link(x, y);
        else if (op == 2)
            cut(x, y);
        else
        {
            expose(x, y);
            if (op == 3)
                toggle(y);
            else
            {
                s = a[y].p;
                printf("%lld\n", s);
            }
        }
    }
}
