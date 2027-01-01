#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int ch[N][2], fa[N], st[N];
bool rev[N];
bool root(int x)
{
    int p = fa[x];
    return ch[p][0] != x && ch[p][1] != x;
}

long long s[N], a[N], v[N];
void up(int x)
{
    s[x] = a[x] + v[x] + s[ch[x][0]] + s[ch[x][1]];
}
void turn(int x)
{
    if (x)
    {
        swap(ch[x][0], ch[x][1]);
        rev[x] ^= 1;
    }
}
void push(int x)
{
    if (!rev[x])
        return;
    turn(ch[x][0]);
    turn(ch[x][1]);
    rev[x] = 0;
}
void rotate(int x)
{
    int y = fa[x], z = fa[y], k = ch[y][1] == x, w = ch[x][k ^ 1];
    if (!root(y))
        ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    ch[y][k] = w;
    if (w)
        fa[w] = y;
    up(y);
    up(x);
}
void splay(int x)
{
    int k = 0, u = x;
    st[++k] = u;
    while (!root(u))
    {
        u = fa[u];
        st[++k] = u;
    }
    while (k)
        push(st[k--]);
    while (!root(x))
    {
        int y = fa[x], z = fa[y];
        if (!root(y))
            rotate((ch[y][1] == x) == (ch[z][1] == y) ? y : x);
        rotate(x);
    }
}
void access(int x)
{
    int p = 0;
    for (int i = x; i; i = fa[i])
    {
        splay(i);
        v[i] += s[ch[i][1]] - s[p];
        ch[i][1] = p;
        up(i);
        p = i;
    }
    splay(x);
}

void link(int x, int y)
{
    access(x);
    turn(x);
    access(y);
    fa[x] = y;
    v[y] += s[x];
    up(y);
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
    for (int i = 1, x, y; i < n; ++i)
    {
        cin >> x >> y;
        link(x, y);
    }
    while (q--)
    {
        int t, x, y;
        cin >> t >> x >> y;
        access(x);
        turn(x);
        access(y);
        if (t == 1)
        {
            fa[x] = ch[y][0] = 0;
            up(y);
            cin >> x >> y;
            link(x, y);
        }
        else
            cout << s[x] * (s[y] - s[x]) << '\n';
    }
}
