#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
struct Jump
{
    int to, l, r;
    int get(int x) const
    {
        return min(r, max(l, x));
    }
} f[30][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> f[0][i].to >> f[0][i].l >> f[0][i].r;
    for (int j = 1; j < 30; ++j)
        for (int i = 1; i <= n; ++i)
        {
            Jump a = f[j - 1][i], b = f[j - 1][a.to];
            f[j][i] = {b.to, b.get(a.l), b.get(a.r)};
        }
    while (q--)
    {
        int s, k, x;
        cin >> s >> k >> x;
        for (int j = 0; j < 30; ++j)
        {
            if (k >> j & 1)
            {
                Jump a = f[j][s];
                x = a.get(x);
                s = a.to;
            }
        }
        cout << x << "\n";
    }
}
