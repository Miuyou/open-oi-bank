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

const int mod = 998244353;
int sz[N];
long long a[N], s[N], w[N], k[N], b[N];
void up(int x)
{
    int u = ch[x][0], v = ch[x][1];
    sz[x] = sz[u] + sz[v] + 1;
    s[x] = (s[u] + s[v] + a[x]) % mod;
    w[x] = (w[u] + w[v] + a[x] * a[x]) % mod;
}
void put(int x, long long u, long long v)
{
    if (!x)
        return;
    w[x] = (u * u % mod * w[x] + 2 * u * v % mod * s[x] + v * v % mod * sz[x]) % mod;
    s[x] = (u * s[x] + v * sz[x]) % mod;
    a[x] = (u * a[x] + v) % mod;
    k[x] = k[x] * u % mod;
    b[x] = (b[x] * u + v) % mod;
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
    if (k[x] != 1 || b[x])
    {
        put(ch[x][0], k[x], b[x]);
        put(ch[x][1], k[x], b[x]);
        k[x] = 1;
        b[x] = 0;
    }
    if (!rev[x])
        return;
    turn(ch[x][0]);
    turn(ch[x][1]);
    rev[x] = 0;
}
void rotate(int x)
{
    int y = fa[x], z = fa[y], dir = ch[y][1] == x, son = ch[x][dir ^ 1];
    if (!root(y))
        ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[x][dir ^ 1] = y;
    fa[y] = x;
    ch[y][dir] = son;
    if (son)
        fa[son] = y;
    up(y);
    up(x);
}
void splay(int x)
{
    int top = 0, p = x;
    st[++top] = p;
    while (!root(p))
    {
        p = fa[p];
        st[++top] = p;
    }
    while (top)
        push(st[top--]);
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
        ch[i][1] = p;
        up(i);
        p = i;
    }
    splay(x);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        cin >> a[i];
        k[i] = 1;
        up(i);
    }
    for (int i = 1, x, y; i < n; ++i)
    {
        cin >> x >> y;
        access(x);
        turn(x);
        fa[x] = y;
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
            int u, v;
            cin >> u >> v;
            put(y, u, v);
        }
        if (t == 2)
        {
            ch[y][0] = fa[x] = 0;
            up(y);
            cin >> x >> y;
            access(x);
            turn(x);
            fa[x] = y;
        }
        if (t == 3)
            cout << s[y] << ' ' << w[y] << '\n';
    }
}
