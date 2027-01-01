#include <bits/stdc++.h>
using namespace std;
const int N = 50010, K = 1010;
const long long inf = 1LL << 60;
int n, k, a[N], u[N], b[N], v[N];
long long d[N], f[3][K];
long long best(int l, int r, int need)
{
    if (!need)
        return 0;
    int x = 0, y = 1, z = 2;
    for (int j = 0; j <= need; ++j)
        f[x][j] = f[y][j] = j ? -inf : 0;
    for (int i = l; i <= r; ++i)
    {
        f[z][0] = 0;
        for (int j = 1; j <= need; ++j)
        {
            f[z][j] = f[y][j];
            if (f[x][j - 1] != -inf)
                f[z][j] = max(f[z][j], f[x][j - 1] + d[i]);
        }
        swap(x, y);
        swap(y, z);
    }
    return f[y][need];
}
bool check(long long t)
{
    long long s = 0;
    for (int i = 1; i <= n; ++i)
    {
        s += a[i] - t * u[i];
        d[i] = b[i] - t * v[i] - (a[i] - t * u[i]);
    }
    long long v1 = best(2, n, k);
    if (k)
        v1 = max(v1, d[1] + best(3, n - 1, k - 1));
    return s + v1 >= 0;
}
int main()
{
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> u[i] >> b[i] >> v[i];
    int l = 0, r = 1000001;
    while (r - l > 1)
    {
        int m = (l + r) / 2;
        if (check(m))
            l = m;
        else
            r = m;
    }
    cout << l << "\n";
}
