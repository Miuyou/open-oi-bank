#include <bits/stdc++.h>
using namespace std;
const int N = 100005;
long long f[N], g[N], a[N];
int q[N];
int main()
{
    int n, c, m;
    cin >> n >> c >> m;
    for (int i = 1; i <= n; ++i)
    {
        int w, v, k;
        cin >> w >> v >> k;
        for (int r = 0; r < w && r <= c; ++r)
        {
            int l = 0, h = 0;
            for (int j = 0, x = r; x <= c; ++j, x += w)
            {
                a[j] = f[x] - 1LL * j * v;
                while (l < h && a[q[h - 1]] <= a[j])
                    --h;
                q[h++] = j;
                while (q[l] < j - k)
                    ++l;
                g[x] = 1LL * j * v + a[q[l]];
            }
        }
        for (int j = 0; j <= c; ++j)
            f[j] = g[j];
    }
    while (m--)
    {
        int x;
        scanf("%d", &x);
        printf("%lld\n", f[x]);
    }
}
