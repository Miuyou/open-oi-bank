#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
bool rev[N];
int m;
long long pw[N], f[N], g[N];
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    f[p] = ((f[l[p]] * 10 + v[p]) % m * pw[sz[r[p]]] + f[r[p]]) % m;
    g[p] = ((g[r[p]] * 10 + v[p]) % m * pw[sz[l[p]]] + g[l[p]]) % m;
}
void flip(int p)
{
    if (!p)
        return;
    swap(l[p], r[p]);
    rev[p] = !rev[p];
    swap(f[p], g[p]);
}
void push(int p)
{
    if (rev[p])
    {
        flip(l[p]);
        flip(r[p]);
        rev[p] = 0;
    }
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    push(p);
    if (k <= sz[l[p]])
    {
        y = p;
        split(l[p], k, x, l[p]);
    }
    else
    {
        x = p;
        split(r[p], k - sz[l[p]] - 1, r[p], y);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        push(x);
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    push(y);
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
int main()
{
    int n, q, root = 0;
    string s;
    cin >> n >> q >> m >> s;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    pw[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        pw[i] = pw[i - 1] * 10 % m;
        v[i] = s[i - 1] - '0';
        up(i);
        root = merge(root, i);
    }
    while (q--)
    {
        int op, a, b, x, y, z;
        scanf("%d%d%d", &op, &a, &b);
        split(root, a - 1, x, y);
        split(y, b - a + 1, y, z);
        if (op == 1)
            flip(y);
        else
            printf("%lld\n", f[y]);
        root = merge(merge(x, y), z);
    }
}
