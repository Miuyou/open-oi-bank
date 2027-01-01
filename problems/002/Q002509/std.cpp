#include <bits/stdc++.h>
using namespace std;
struct Line
{
    long long k, b;
    int id;
    long long val(long long x)
    {
        return k * x + b;
    }
} q[500010];
bool bad(Line a, Line b, Line c)
{
    return (__int128)(a.b - b.b) * (c.k - b.k) >= (__int128)(b.b - c.b) * (b.k - a.k);
}
int main()
{
    int n, l = 0, r = 0;
    scanf("%d", &n);
    long long u = 0, t = 0, sum = 0;
    for (int i = 1; i <= n; ++i)
    {
        int a;
        scanf("%d", &a);
        if (!a)
        {
            ++t;
            sum += u + 1;
            while (l < r && q[l].val(t) < q[l + 1].val(t))
                ++l;
        }
        else
        {
            ++u;
            Line z = {u, q[l].val(t) - a - u * t, i};
            while (l < r && bad(q[r - 1], q[r], z))
                --r;
            q[++r] = z;
        }
        printf("%lld %d\n", sum - q[l].val(t), q[l].id);
    }
}
