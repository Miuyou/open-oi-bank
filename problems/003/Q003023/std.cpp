#include <bits/stdc++.h>
using namespace std;
const int N = 200005;
int power(int x, long long k, int m)
{
    int ans = 1 % m;
    x %= m;
    while (k)
    {
        if (k & 1)
            ans = 1LL * ans * x % m;
        x = 1LL * x * x % m;
        k >>= 1;
    }
    return ans;
}
struct Node
{
    int v;
    bool zero;
} t[N * 4];
int p;
Node join(Node a, Node b)
{
    return {(int)(1LL * a.v * b.v % (p - 1)), a.zero || b.zero};
}
void change(int u, int l, int r, int pos, int x)
{
    if (l == r)
    {
        t[u] = {x % (p - 1), x == 0};
        return;
    }
    int mid = (l + r) / 2;
    if (pos <= mid)
        change(u * 2, l, mid, pos, x);
    else
        change(u * 2 + 1, mid + 1, r, pos, x);
    t[u] = join(t[u * 2], t[u * 2 + 1]);
}
Node query(int u, int l, int r, int a, int b)
{
    if (a <= l && r <= b)
        return t[u];
    int mid = (l + r) / 2;
    if (b <= mid)
        return query(u * 2, l, mid, a, b);
    if (a > mid)
        return query(u * 2 + 1, mid + 1, r, a, b);
    return join(query(u * 2, l, mid, a, b), query(u * 2 + 1, mid + 1, r, a, b));
}
int main()
{
    int n, q;
    scanf("%d%d%d", &n, &q, &p);
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        change(1, 1, n, i, x);
    }
    while (q--)
    {
        int op, l, r, a;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
            change(1, 1, n, l, r);
        else
        {
            scanf("%d", &a);
            Node x = query(1, 1, n, l, r);
            if (x.zero)
                puts("1");
            else if (a % p == 0)
                puts("0");
            else
                printf("%d\n", power(a, x.v, p));
        }
    }
}
