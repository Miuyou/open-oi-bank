#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, q, a[N], f[60][N];
long long sum, cnt[N];
void build(int b, long long w)
{
    long long z = w / sum * n, t = 0;
    w %= sum;
    int j = 0;
    for (int i = 0; i < n; ++i)
    {
        int x = b * n + i;
        if (!w)
        {
            f[0][x] = (1 - b) * n + i;
            cnt[x] = z;
            continue;
        }
        while (t < w)
        {
            t += a[j % n];
            ++j;
        }
        cnt[x] = z + j - i;
        f[0][x] = (1 - b) * n + j % n;
        t -= a[i];
    }
}
int main()
{
    long long u, v;
    cin >> n >> q >> u >> v;
    for (int i = 0; i < n; ++i)
    {
        cin >> a[i];
        sum += a[i];
    }
    build(0, u);
    build(1, v);
    for (int i = 1; i < 60; ++i)
        for (int x = 0; x < 2 * n; ++x)
            f[i][x] = f[i - 1][f[i - 1][x]];
    while (q--)
    {
        int x;
        long long k;
        cin >> x >> k;
        --x;
        --k;
        for (int i = 0; i < 60; ++i)
            if (k >> i & 1)
                x = f[i][x];
        cout << x % n + 1 << " " << cnt[x] << "\n";
    }
}
