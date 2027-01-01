#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int fa[N], ch[N][2], st[N];
bool rev[N];
int sz[N];
bool isRoot(int x)
{
    int y = fa[x];
    return ch[y][0] != x && ch[y][1] != x;
}
void up(int x)
{
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + 1;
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
int findRoot(int x)
{
    access(x);
    while (true)
    {
        down(x);
        if (!ch[x][0])
            break;
        x = ch[x][0];
    }
    splay(x);
    return x;
}
int main()
{
    int n, q, s = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        sz[i] = 1;
    while (q--)
    {
        int a, b;
        scanf("%d%d", &a, &b);
        int x = (a + s) % n + 1, y = (b + s) % n + 1;
        makeRoot(x);
        if (findRoot(y) != x)
        {
            fa[x] = y;
            s = 1;
        }
        else
        {
            access(y);
            s = 0;
            if (sz[y] == 2)
            {
                ch[y][0] = 0;
                fa[x] = 0;
                up(y);
                s = 2;
            }
        }
        printf("%d\n", s);
    }
}
