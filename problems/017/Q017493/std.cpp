#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
struct line
{
    long long m, b;
    long long get(long long x) const
    {
        return m * x + b;
    }
} q[N];
bool bad(line a, line b, line c)
{
    return (__int128)(b.b - a.b) * (b.m - c.m) >= (__int128)(c.b - b.b) * (a.m - b.m);
}
int main()
{
    int n, l = 0, r = 0;
    cin >> n;
    long long f = 0;
    for (int i = 1; i <= n; ++i)
    {
        long long x, p, c;
        cin >> x >> p >> c;
        long long z = 2 * x + p;
        while (l < r && q[l + 1].get(z) <= q[l].get(z))
            ++l;
        f = x * x + p * x + c + q[l].get(z);
        line t = {-x, f + x * x};
        while (l < r && bad(q[r - 1], q[r], t))
            --r;
        q[++r] = t;
    }
    cout << f;
}
