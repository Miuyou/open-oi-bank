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
int query(int p, int q, int k, int x)
{
    int ans = 0;
    for (int i = B - 1; i >= 0; --i)
    {
        int c = tr[tr[q].son[0]].cnt - tr[tr[p].son[0]].cnt;
        int can[2] = {min(k, c), max(0, k - c)};
        int b = (x >> i & 1) ^ 1;
        if (can[b])
            ans += 1 << i;
        else
            b ^= 1;
        k = can[b];
        p = tr[p].son[b];
        q = tr[q].son[b];
    }
    return ans;
}
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        root[i] = insert(root[i - 1], x);
    }
    while (q--)
    {
        int l, r, k, x;
        scanf("%d%d%d%d", &l, &r, &k, &x);
        printf("%d\n", query(root[l - 1], root[r], k, x));
    }
}
