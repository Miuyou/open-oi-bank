#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int fa[N], ch[N][2], st[N];
bool rev[N];
long long a[N], s[N];
bool root(int x)
{
    return ch[fa[x]][0] != x && ch[fa[x]][1] != x;
}
void up(int x)
{
    s[x] = s[ch[x][0]] + a[x] + s[ch[x][1]];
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
    rev[x] = 0;
}
void rotate(int x)
{
    int y = fa[x], z = fa[y], d = ch[y][1] == x, w = ch[x][d ^ 1];
    if (!root(y))
        ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][d ^ 1] = y;
    fa[y] = x;
    ch[y][d] = w;
    if (w)
        fa[w] = y;
    up(y);
    up(x);
}
void splay(int x)
{
    int u = x, t = 0;
    st[++t] = u;
    while (!root(u))
    {
        u = fa[u];
        st[++t] = u;
    }
    while (t)
        down(st[t--]);
    while (!root(x))
    {
        int y = fa[x], z = fa[y];
        if (!root(y))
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
    for (int y = 0; x; y = x, x = fa[x])
    {
        splay(x);
        ch[x][1] = y;
        up(x);
    }
}
void makeroot(int x)
{
    access(x);
    splay(x);
    flip(x);
}
int find(int x)
{
    access(x);
    splay(x);
    down(x);
    while (ch[x][0])
    {
        x = ch[x][0];
        down(x);
    }
    splay(x);
    return x;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        s[i] = a[i];
    }
    while (q--)
    {
        int op, x, y;
        cin >> op >> x >> y;
        if (op == 1)
        {
            makeroot(x);
            fa[x] = y;
        }
        else if (op == 2)
        {
            makeroot(x);
            access(y);
            splay(y);
            ch[y][0] = fa[x] = 0;
            up(y);
        }
        else if (op == 3)
        {
            access(x);
            splay(x);
            a[x] = y;
            up(x);
        }
        else
        {
            makeroot(x);
            if (find(y) != x)
                cout << -1 << '\n';
            else
            {
                access(y);
                splay(y);
                cout << s[y] << '\n';
            }
        }
    }
}
