#include <bits/stdc++.h>
using namespace std;
const int N = 50010, mod = 1000000007;
struct Pair
{
    long long val;
    int cnt;
};
Pair best(Pair a, Pair b)
{
    if (a.val != b.val)
        return a.val > b.val ? a : b;
    return {a.val, (a.cnt + b.cnt) % mod};
}
Pair add(Pair a, Pair b)
{
    return {a.val + b.val, int(1LL * a.cnt * b.cnt % mod)};
}
Pair bad = {-(1LL << 60), 0}, f[16][N][2];
int a[N];
void scan(int k, int p, int end, int step)
{
    for (int b = 0; b <= 1; ++b)
    {
        Pair x = bad, y = bad;
        if (b)
            y = {a[p], 1};
        else
            x = {0, 1};
        f[k][p][b] = best(x, y);
        for (int i = p + step; i != end; i += step)
        {
            Pair t = best(x, y);
            y = add(x, {a[i], 1});
            x = t;
            f[k][i][b] = best(x, y);
        }
    }
}
Pair query(int l, int r)
{
    if (l == r)
        return best({0, 1}, {a[l], 1});
    int k = 31 - __builtin_clz(l ^ r);
    Pair ans = bad;
    for (int i = 0; i < 2; ++i)
        for (int j = 0; i + j < 2; ++j)
            ans = best(ans, add(f[k][l][i], f[k][r][j]));
    return ans;
}
int main()
{
    int n, q;
    scanf("%d%d", &n, &q);
    for (int i = 0; i < n; ++i)
        scanf("%d", &a[i]);
    for (int k = 0; (1 << k) < n; ++k)
    {
        int d = 1 << k;
        for (int l = 0; l + d < n; l += 2 * d)
        {
            scan(k, l + d - 1, l - 1, -1);
            scan(k, l + d, min(l + 2 * d, n), 1);
        }
    }
    while (q--)
    {
        int l, r;
        scanf("%d%d", &l, &r);
        Pair t = query(l - 1, r - 1);
        printf("%lld %d\n", t.val, t.cnt);
    }
}
