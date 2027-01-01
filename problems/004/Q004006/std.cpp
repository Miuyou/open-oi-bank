#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int B = 30;
struct Node
{
    int son[2], last;
} tr[N * (B + 1)];
int root[N], tot;
int a[N];
int copyNode(int p, int id)
{
    tr[++tot] = tr[p];
    tr[tot].last = id;
    return tot;
}
int insert(int p, int x, int id)
{
    int q = copyNode(p, id), rt = q;
    for (int i = B - 1; i >= 0; --i)
    {
        int b = x >> i & 1;
        int v = copyNode(tr[q].son[b], id);
        tr[q].son[b] = v;
        q = v;
    }
    return rt;
}
pair<int, int> solve(int l, int r, int x)
{
    if (l > r)
        return {-1, 0};
    int p = root[r];
    for (int i = B - 1; i >= 0; --i)
    {
        int b = (x >> i & 1) ^ 1;
        if (tr[tr[p].son[b]].last < l)
            b ^= 1;
        p = tr[p].son[b];
    }
    int j = tr[p].last;
    return {a[j] ^ x, j};
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        root[i] = insert(root[i - 1], a[i], i);
    }
    while (q--)
    {
        int l, r, p;
        scanf("%d%d%d", &l, &r, &p);
        auto ans = max(solve(l, p - 1, a[p]), solve(p + 1, r, a[p]));
        printf("%d %d\n", ans.first, ans.second);
    }
}
