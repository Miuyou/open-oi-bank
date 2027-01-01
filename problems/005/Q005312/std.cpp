#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int ch[N][2], fa[N], st[N];
bool rev[N];
bool root(int x)
{
    int p = fa[x];
    return ch[p][0] != x && ch[p][1] != x;
}

int f[N], w[N], mx[N], u[N], v[N];
int get(int x)
{
    return f[x] == x ? x : f[x] = get(f[x]);
}
void up(int x)
{
    mx[x] = x;
    for (int p : ch[x])
        if (p && w[mx[p]] > w[mx[x]])
            mx[x] = mx[p];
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

void cut(int x, int y)
{
    access(x);
    turn(x);
    access(y);
    fa[x] = ch[y][0] = 0;
    up(y);
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        f[i] = i;
        w[i] = -1;
        mx[i] = i;
    }
    int c = n;
    long long ans = 0;
    for (int i = n + 1; i <= n + q; ++i)
    {
        int x, y;
        cin >> x >> y >> w[i];
        u[i] = x;
        v[i] = y;
        mx[i] = i;
        int a = get(x), b = get(y);
        if (a != b)
        {
            f[a] = b;
            --c;
        }
        else
        {
            access(x);
            turn(x);
            access(y);
            int p = mx[y];
            if (w[p] <= w[i])
            {
                cout << c << ' ' << ans << '\n';
                continue;
            }
            ans -= w[p];
            cut(u[p], p);
            cut(v[p], p);
        }
        access(x);
        turn(x);
        fa[x] = i;
        fa[i] = y;
        ans += w[i];
        cout << c << ' ' << ans << '\n';
    }
}
