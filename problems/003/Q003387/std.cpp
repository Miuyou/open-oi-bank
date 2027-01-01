#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 20;
int f[N];
long long g[N];
int main()
{
    int m, n, q;
    cin >> m >> n >> q;
    for (int i = 1; i <= n; ++i)
    {
        int s, c;
        scanf("%d%d", &s, &c);
        ++f[s];
        g[s] += c;
    }
    for (int i = 0; i < m; ++i)
    {
        for (int s = 0; s < (1 << m); ++s)
        {
            if (s >> i & 1)
                continue;
            int t = s | (1 << i);
            f[s] += f[t];
            g[s] += g[t];
        }
    }
    while (q--)
    {
        int t, a, b;
        scanf("%d%d%d", &t, &a, &b);
        int cnt = f[t] - f[t | a] - f[t | b] + f[t | a | b];
        long long sum = g[t] - g[t | a] - g[t | b] + g[t | a | b];
        printf("%d %lld\n", cnt, sum);
    }
}
