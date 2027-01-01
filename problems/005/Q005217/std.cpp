#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int f[18][N];
int main()
{
    int n, q, z = 0;
    cin >> n >> q;
    for (int i = 1; i <= n; ++i)
        cin >> f[0][i];
    for (int j = 1; j <= 17; ++j)
        for (int i = 1; i + (1 << j) - 1 <= n; ++i)
            f[j][i] = gcd(f[j - 1][i], f[j - 1][i + (1 << (j - 1))]);
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int l = (x + z) % n + 1, r = (y + z) % n + 1;
        if (l > r)
            swap(l, r);
        int p = l;
        for (int j = 17; j >= 0; --j)
            if (p + (1 << j) - 1 <= r && f[j][p] % f[0][l] == 0)
                p += 1 << j;
        z = p > r ? 0 : p - l + 1;
        printf("%d\n", z);
    }
}
