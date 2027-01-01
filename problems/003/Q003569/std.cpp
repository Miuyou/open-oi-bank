#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], sz[N], pri[N], v[N];
bool rev[N];
struct node
{
    int a, b;
} t[N];
node join(node x, node y)
{
    int k = min(x.b, y.a);
    return {x.a + y.a - k, x.b + y.b - k};
}
void up(int p)
{
    sz[p] = sz[l[p]] + 1 + sz[r[p]];
    node x = {1 - v[p], v[p]};
    t[p] = join(join(t[l[p]], x), t[r[p]]);
}
void flip(int p)
{
    if (!p)
        return;
    swap(l[p], r[p]);
    rev[p] = !rev[p];
    v[p] ^= 1;
    swap(t[p].a, t[p].b);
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
    cin >> n >> q >> s;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + n + 1, 1);
    shuffle(pri + 1, pri + n + 1, rng);
    for (int i = 1; i <= n; ++i)
    {
        v[i] = s[i - 1] == '(';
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
            printf("%d\n", sz[y] - t[y].a - t[y].b);
        root = merge(merge(x, y), z);
    }
}
