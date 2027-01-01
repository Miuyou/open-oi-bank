#include <bits/stdc++.h>
using namespace std;
const int N = 100000 + 10;
const int B = 30;
struct Node
{
    int son[2], cnt;
} tr[N * (B + 1)];
int root[N], tot;
int copyNode(int p)
{
    tr[++tot] = tr[p];
    ++tr[tot].cnt;
    return tot;
}
int insert(int p, int x)
{
    int q = copyNode(p), rt = q;
    for (int i = B - 1; i >= 0; --i)
    {
        int b = x >> i & 1;
        int v = copyNode(tr[q].son[b]);
        tr[q].son[b] = v;
        q = v;
    }
    return rt;
}
int mask[N];
int query(int p, int x, int s)
{
    int ans = 0;
    for (int i = B - 1; i >= 0 && p; --i)
    {
        int b = s >> i & 1;
        if (x >> i & 1)
        {
            ans += tr[tr[p].son[b]].cnt;
            b ^= 1;
        }
        p = tr[p].son[b];
    }
    return ans;
}
int main()
{
    int q;
    cin >> q;
    for (int i = 1; i <= q; ++i)
    {
        int op, v, x;
        scanf("%d%d%d", &op, &v, &x);
        root[i] = root[v];
        mask[i] = mask[v];
        if (op == 1)
            root[i] = insert(root[v], x ^ mask[v]);
        else if (op == 2)
            mask[i] ^= x;
        else
            printf("%d\n", query(root[v], x, mask[v]));
    }
}
