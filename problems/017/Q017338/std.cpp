#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
const long long inf = 1LL << 60;
long long f[3] = {0, inf, inf}, g[3] = {1, 0, 0}, h[3], w[3];
void add(int x, int y, long long c, int cnt)
{
    if (f[x] == inf)
        return;
    long long v = f[x] + c, z = g[x] * cnt % mod;
    if (v < h[y])
    {
        h[y] = v;
        w[y] = z;
    }
    else if (v == h[y])
        w[y] = (w[y] + z) % mod;
}
int main()
{
    int n;
    cin >> n;
    while (n--)
    {
        long long a, b, c, d;
        cin >> a >> b >> c >> d;
        fill(h, h + 3, inf);
        fill(w, w + 3, 0);
        add(0, 0, 2 * a, 1);
        add(0, 0, b, 1);
        add(0, 1, a + c, 2);
        add(0, 1, d, 2);
        add(0, 2, 2 * c, 1);
        add(0, 2, a + d, 2);
        add(1, 0, a, 1);
        add(1, 1, c, 1);
        add(1, 2, d, 1);
        add(2, 0, 0, 1);
        copy(h, h + 3, f);
        copy(w, w + 3, g);
    }
    cout << f[0] << " " << g[0];
}
