#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int l[N], r[N], pri[N], key[N], cnt[N], sz[N], tot;
long long s[N];
void up(int p)
{
    sz[p] = sz[l[p]] + sz[r[p]] + cnt[p];
    s[p] = s[l[p]] + s[r[p]] + 1LL * key[p] * cnt[p];
}
void split(int p, int k, int &x, int &y)
{
    if (!p)
    {
        x = y = 0;
        return;
    }
    if (key[p] <= k)
    {
        x = p;
        split(r[p], k, r[p], y);
    }
    else
    {
        y = p;
        split(l[p], k, x, l[p]);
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
int main()
{
    int q, root = 0;
    cin >> q;
    mt19937 rng(chrono::steady_clock::now().time_since_epoch().count());
    iota(pri + 1, pri + q + 1, 1);
    shuffle(pri + 1, pri + q + 1, rng);
    long long ans = 0;
    while (q--)
    {
        int op, x, a, b, c;
        scanf("%d%d", &op, &x);
        split(root, x, a, c);
        split(a, x - 1, a, b);
        long long d = 1LL * x * sz[a] - s[a] + s[c] - 1LL * x * sz[c];
        if (op == 1)
        {
            ans += d;
            if (!b)
            {
                b = ++tot;
                key[b] = x;
            }
            cnt[b]++;
            up(b);
        }
        else if (b)
        {
            ans -= d;
            if (!--cnt[b])
                b = 0;
            else
                up(b);
        }
        root = merge(merge(a, b), c);
        printf("%lld\n", ans);
    }
}
