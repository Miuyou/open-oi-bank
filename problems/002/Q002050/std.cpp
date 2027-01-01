#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int b[N], tr[N], m;
void add(int x, int v)
{
    for (++x; x <= m; x += x & -x)
        tr[x] += v;
}
int pre(int x)
{
    int ans = 0;
    for (++x; x; x -= x & -x)
        ans += tr[x];
    return ans;
}
int main()
{
    int n, q;
    scanf("%d%d%d", &n, &m, &q);
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &b[i]);
        add(b[i], 1);
    }
    int s = 0;
    while (q--)
    {
        int op;
        scanf("%d", &op);
        if (op == 1)
        {
            int d;
            scanf("%d", &d);
            s = ((s + d) % m + m) % m;
        }
        else if (op == 2)
        {
            int i, x;
            scanf("%d%d", &i, &x);
            add(b[i], -1);
            b[i] = (x - s + m) % m;
            add(b[i], 1);
        }
        else
        {
            int l, r;
            scanf("%d%d", &l, &r);
            l = (l - s + m) % m;
            r = (r - s + m) % m;
            printf("%d\n", pre(r) - pre(l - 1) + (l > r ? n : 0));
        }
    }
}
