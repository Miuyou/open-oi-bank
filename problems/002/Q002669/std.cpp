#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], pri[N], key[N], root, tot;
long long cnt[N], sz[N];
void up(int p)
{
    sz[p] = sz[l[p]] + sz[r[p]] + cnt[p];
}
void split(int p, int v, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    if (key[p] <= v)
    {
        x = p;
        split(r[p], v, r[p], y);
    }
    else
    {
        y = p;
        split(l[p], v, x, l[p]);
    }
    up(p);
}
int merge(int x, int y)
{
    if (!x || !y)
        return x + y;
    if (pri[x] < pri[y])
    {
        r[x] = merge(r[x], y);
        up(x);
        return x;
    }
    l[y] = merge(x, l[y]);
    up(y);
    return y;
}
int kth(int p, long long k)
{
    if (k > sz[p])
        return 0;
    while (k <= sz[l[p]] || k > sz[l[p]] + cnt[p])
    {
        if (k <= sz[l[p]])
            p = l[p];
        else
        {
            k -= sz[l[p]] + cnt[p];
            p = r[p];
        }
    }
    return key[p];
}
int main()
{
    int q;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    while (q--)
    {
        int op, x, v, a, b, c;
        scanf("%d", &op);
        if (op == 4)
        {
            long long k;
            scanf("%lld", &k);
            printf("%d\n", kth(root, k));
            continue;
        }
        scanf("%d", &x);
        split(root, x, a, c);
        split(a, x - 1, a, b);
        if (op == 3)
            printf("%lld %lld\n", sz[a], sz[b]);
        else
        {
            scanf("%d", &v);
            if (op == 1)
            {
                if (!b)
                {
                    b = ++tot;
                    key[b] = x;
                }
                cnt[b] += v;
                up(b);
            }
            else if (b)
            {
                cnt[b] -= v;
                if (cnt[b] <= 0)
                    b = 0;
                else
                    up(b);
            }
        }
        root = merge(merge(a, b), c);
    }
}
