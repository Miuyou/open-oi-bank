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
int best[N];
long long ways[N];
pair<int, int> query(int p, int x)
{
    int ans = 0;
    for (int i = B - 1; i >= 0; --i)
    {
        int b = x >> i & 1;
        if (!tr[p].son[b])
        {
            ans += 1 << i;
            b ^= 1;
        }
        p = tr[p].son[b];
    }
    return {ans, tr[p].cnt};
}
int main()
{
    int q;
    cin >> q;
    best[0] = INT_MAX;
    for (int i = 1; i <= q; ++i)
    {
        int v, x;
        scanf("%d%d", &v, &x);
        best[i] = best[v];
        ways[i] = ways[v];
        if (root[v])
        {
            auto [d, c] = query(root[v], x);
            if (d < best[i])
            {
                best[i] = d;
                ways[i] = c;
            }
            else if (d == best[i])
                ways[i] += c;
        }
        root[i] = insert(root[v], x);
        if (ways[i])
            printf("%d %lld\n", best[i], ways[i]);
        else
            printf("-1 0\n");
    }
}
