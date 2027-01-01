#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
struct node
{
    long long s, p;
};
node join(node a, node b)
{
    return {a.s + b.s, min(a.p, a.s + b.p)};
}
node f[2][N];
int a[2][N], t[2], b[N];
void push(int k, int x)
{
    int i = ++t[k];
    a[k][i] = x;
    node v = {x, min(0, x)};
    if (k == 0)
        f[k][i] = join(v, f[k][i - 1]);
    else
        f[k][i] = join(f[k][i - 1], v);
}
void pop(int k)
{
    if (!t[k] && t[k ^ 1])
    {
        int n = 0;
        for (int i = t[0]; i >= 1; --i)
            b[++n] = a[0][i];
        for (int i = 1; i <= t[1]; ++i)
            b[++n] = a[1][i];
        t[0] = t[1] = 0;
        int m = (n + 1 - k) / 2;
        for (int i = m; i >= 1; --i)
            push(0, b[i]);
        for (int i = m + 1; i <= n; ++i)
            push(1, b[i]);
    }
    if (t[k])
        t[k]--;
}
int main()
{
    int q;
    scanf("%d", &q);
    while (q--)
    {
        int op, x;
        scanf("%d", &op);
        if (op <= 2)
        {
            scanf("%d", &x);
            push(op - 1, x);
        }
        else
            pop(op - 3);
        printf("%lld\n", -join(f[0][t[0]], f[1][t[1]]).p);
    }
}
