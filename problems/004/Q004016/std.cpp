#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int B = 30;
struct Node
{
    int son[2], cnt, last;
} tr[N * (B + 1)];
int root[N], tot;
int copyNode(int p)
{
    tr[++tot] = tr[p];
    ++tr[tot].cnt;
    return tot;
}
int insert(int p, int x, int id)
{
    int q = copyNode(p), rt = q;
    for (int i = B - 1; i >= 0; --i)
    {
        int b = x >> i & 1;
        int v = copyNode(tr[q].son[b]);
        tr[q].son[b] = v;
        q = v;
    }
    tr[q].last = id;
    return rt;
}
int fa[N][17], dep[N], a[N];
int jump(int u, int k)
{
    for (int i = 0; i < 17; ++i)
        if (k >> i & 1)
            u = fa[u][i];
    return u;
}
int query(int p, int q, int x)
{
    for (int i = B - 1; i >= 0; --i)
    {
        int b = x >> i & 1;
        if (tr[tr[p].son[b]].cnt == tr[tr[q].son[b]].cnt)
            b ^= 1;
        p = tr[p].son[b];
        q = tr[q].son[b];
    }
    return tr[q].last;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    root[1] = insert(0, a[1], 1);
    for (int i = 2; i <= n; ++i)
    {
        scanf("%d", &fa[i][0]);
        dep[i] = dep[fa[i][0]] + 1;
        for (int j = 1; j < 17; ++j)
            fa[i][j] = fa[fa[i][j - 1]][j - 1];
        root[i] = insert(root[fa[i][0]], a[i], i);
    }
    while (q--)
    {
        int u, l, r, x;
        scanf("%d%d%d%d", &u, &l, &r, &x);
        if (l > dep[u])
        {
            printf("-1 0\n");
            continue;
        }
        int b = jump(u, l), c = jump(u, min(r, dep[u]) + 1);
        int v = query(root[c], root[b], x);
        printf("%d %d\n", a[v] ^ x, v);
    }
}
