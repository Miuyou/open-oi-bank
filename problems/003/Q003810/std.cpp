#include <bits/stdc++.h>
using namespace std;
const int N = 1000005;
int p[N], lp[N], tot;
void sieve(int n)
{
    for (int i = 2; i <= n; ++i)
    {
        if (!lp[i])
        {
            lp[i] = i;
            p[++tot] = i;
        }
        for (int j = 1; j <= tot && p[j] <= lp[i] && p[j] <= n / i; ++j)
            lp[i * p[j]] = p[j];
    }
}
int core[N], e[N];
void prepare(int n)
{
    sieve(n);
    for (int i = 2; i <= n; ++i)
    {
        int x = i / lp[i];
        if (lp[x] == lp[i])
        {
            e[i] = e[x] + 1;
            core[i] = core[x];
        }
        else
        {
            e[i] = 1;
            core[i] = x;
        }
    }
}
int tau[N];
void divisors(int n)
{
    prepare(n);
    tau[1] = 1;
    for (int i = 2; i <= n; ++i)
        tau[i] = tau[core[i]] * (e[i] + 1);
}
int a[200005], n;
long long tr[200005];
void add(int x, int v)
{
    for (; x <= n; x += x & -x)
        tr[x] += v;
}
long long sum(int x)
{
    long long v = 0;
    for (; x; x -= x & -x)
        v += tr[x];
    return v;
}
int main()
{
    int q, v = 1;
    scanf("%d%d", &n, &q);
    set<int> s;
    for (int i = 1; i <= n; ++i)
    {
        scanf("%d", &a[i]);
        add(i, a[i]);
        v = max(v, a[i]);
        if (a[i] > 2)
            s.insert(i);
    }
    divisors(v);
    while (q--)
    {
        int op, l, r;
        scanf("%d%d%d", &op, &l, &r);
        if (op == 2)
        {
            printf("%lld\n", sum(r) - sum(l - 1));
            continue;
        }
        auto it = s.lower_bound(l);
        while (it != s.end() && *it <= r)
        {
            int x = *it;
            add(x, tau[a[x]] - a[x]);
            a[x] = tau[a[x]];
            if (a[x] <= 2)
                it = s.erase(it);
            else
                ++it;
        }
    }
}
