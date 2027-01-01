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
int query(int p, int q, int x)
{
    int ans = 0;
    for (int i = B - 1; i >= 0; --i)
    {
        int b = (x >> i & 1) ^ 1;
        if (tr[tr[q].son[b]].cnt > tr[tr[p].son[b]].cnt)
            ans += 1 << i;
        else
            b ^= 1;
        p = tr[p].son[b];
        q = tr[q].son[b];
    }
    return ans;
}
int main()
{
    int q, n = 0, s = 0;
    cin >> q;
    root[1] = insert(0, 0);
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            int x;
            scanf("%d", &x);
            s ^= x;
            ++n;
            root[n + 1] = insert(root[n], s);
        }
        else
        {
            int l, r, x;
            scanf("%d%d%d", &l, &r, &x);
            printf("%d\n", query(root[n - r], root[n - l + 1], s ^ x));
        }
    }
}
