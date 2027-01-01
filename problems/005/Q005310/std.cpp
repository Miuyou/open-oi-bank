#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
int ch[N][2], fa[N];

bool root(int x)
{
    int p = fa[x];
    return ch[p][0] != x && ch[p][1] != x;
}

int sz[N];
void up(int x)
{
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + 1;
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

int kth(int x, int k)
{
    while (1)
    {
        int y = ch[x][1];
        if (sz[y] == k)
        {
            splay(x);
            return x;
        }
        if (sz[y] > k)
            x = y;
        else
        {
            k -= sz[y] + 1;
            x = ch[x][0];
        }
    }
}

int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        fa[i] = min(i + x, n + 1);
        sz[i] = 1;
    }
    sz[n + 1] = 1;
    while (q--)
    {
        int t, x, k;
        cin >> t >> x >> k;
        access(x);
        if (t == 1)
        {
            fa[ch[x][0]] = 0;
            ch[x][0] = 0;
            fa[x] = min(x + k, n + 1);
            up(x);
        }
        else
        {
            int d = sz[x] - 1;
            cout << d << ' ' << (k >= d ? 0 : kth(x, k)) << '\n';
        }
    }
}
