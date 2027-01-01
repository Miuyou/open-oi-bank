#include <bits/stdc++.h>
using namespace std;
const int N = 60000 + 10;
long long a[N], tag[N];
vector<long long> b[N];
int n, B;
int id(int x)
{
    return (x - 1) / B;
}
int L(int k)
{
    return k * B + 1;
}
int R(int k)
{
    return min(n, (k + 1) * B);
}
void build(int k)
{
    b[k].assign(a + L(k), a + R(k) + 1);
    sort(b[k].begin(), b[k].end());
}
int main()
{
    int q;
    cin >> n >> q;
    B = sqrt(n);
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &a[i]);
    for (int i = 0; i <= id(n); ++i)
        build(i);
    while (q--)
    {
        int op, l, r;
        long long x, ans = LLONG_MIN;
        scanf("%d%d%d%lld", &op, &l, &r, &x);
        for (int k = id(l); k <= id(r); ++k)
        {
            if (l <= L(k) && R(k) <= r)
            {
                if (op == 1)
                    tag[k] += x;
                else
                {
                    auto it = lower_bound(b[k].begin(), b[k].end(), x - tag[k]);
                    if (it != b[k].begin())
                        ans = max(ans, *prev(it) + tag[k]);
                }
            }
            else
            {
                for (int i = max(l, L(k)); i <= min(r, R(k)); ++i)
                {
                    if (op == 1)
                        a[i] += x;
                    else if (a[i] + tag[k] < x)
                        ans = max(ans, a[i] + tag[k]);
                }
                if (op == 1)
                    build(k);
            }
        }
        if (op == 2)
        {
            if (ans == LLONG_MIN)
                puts("NONE");
            else
                printf("%lld\n", ans);
        }
    }
}
