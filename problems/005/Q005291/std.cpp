#include <bits/stdc++.h>
using namespace std;
const int N = 1210;
int n, m, q;
long long a[N][N], b[N][N], c[N][N], f[N][N];
void add(int x, int y, long long d)
{
    for (int i = x; i <= n; i += i & -i)
        for (int j = y; j <= m; j += j & -j)
        {
            a[i][j] += d;
            b[i][j] += d * (x - 1);
            c[i][j] += d * (y - 1);
            f[i][j] += d * (x - 1) * (y - 1);
        }
}
long long get(int x, int y)
{
    long long z = 0;
    for (int i = x; i; i -= i & -i)
        for (int j = y; j; j -= j & -j)
            z += a[i][j] * x * y - b[i][j] * y - c[i][j] * x + f[i][j];
    return z;
}
int main()
{
    cin >> n >> m >> q;
    while (q--)
    {
        int t, x, y, l, r, d;
        cin >> t >> x >> y >> l >> r;
        if (t == 1)
        {
            cin >> d;
            add(x, l, d);
            add(x, r + 1, -d);
            add(y + 1, l, -d);
            add(y + 1, r + 1, d);
        }
        else
            cout << get(y, r) - get(y, l - 1) - get(x - 1, r) + get(x - 1, l - 1) << '\n';
    }
}
