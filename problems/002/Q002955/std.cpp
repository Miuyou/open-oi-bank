#include <bits/stdc++.h>
using namespace std;
const int N = 1000005, Q = 200005;
int f[N];
void init(int n, int p)
{
    f[1] = 1;
    for (int i = 2; i <= n; ++i)
        f[i] = 1LL * (p - p / i) * f[p % i] % p;
}
int tr[N], head[N], nxt[Q], l[Q], ans[Q], p;
void add(int x)
{
    for (; x < p; x += x & -x)
        ++tr[x];
}
int sum(int x)
{
    int res = 0;
    for (; x; x -= x & -x)
        res += tr[x];
    return res;
}
int main()
{
    int q;
    scanf("%d%d", &p, &q);
    init(p - 1, p);
    for (int i = 1; i <= q; ++i)
    {
        int r;
        scanf("%d%d", &l[i], &r);
        nxt[i] = head[r];
        head[r] = i;
    }
    for (int r = 1; r < p; ++r)
    {
        if (f[r] < r)
            add(f[r]);
        for (int i = head[r]; i; i = nxt[i])
            ans[i] = sum(r) - sum(l[i] - 1);
    }
    for (int i = 1; i <= q; ++i)
        printf("%d\n", ans[i]);
}
