#include <bits/stdc++.h>
using namespace std;
const int N = 100010, V = 1000000000;
struct Jump
{
    int to, l, r;
    long long a, b;
    int get(int x) const
    {
        return min(r, max(l, x));
    }
    long long cost(int x) const
    {
        return max({0LL, a - x, b - V + x});
    }
} f[30][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int p, l, r;
        cin >> p >> l >> r;
        f[0][i] = {p, l, r, l, V - r};
    }
    for (int j = 1; j < 30; ++j)
        for (int i = 1; i <= n; ++i)
        {
            Jump a = f[j - 1][i], b = f[j - 1][a.to];
            f[j][i] = {b.to, b.get(a.l), b.get(a.r), a.a + b.cost(a.l), a.b + b.cost(a.r)};
        }
    while (q--)
    {
        int s, k, x;
        cin >> s >> k >> x;
        long long ans = 0;
        for (int j = 0; j < 30; ++j)
        {
            if (k >> j & 1)
            {
                Jump a = f[j][s];
                ans += a.cost(x);
                x = a.get(x);
                s = a.to;
            }
        }
        cout << x << " " << ans << "\n";
    }
}
