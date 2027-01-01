#include <bits/stdc++.h>
using namespace std;
long long a[305][305], b[305][305], c[305][305];
void read(long long t[][305], int &n, int &m)
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; ++i)
        for (int j = 1; j <= m; ++j)
            scanf("%lld", &t[i][j]);
}
int main()
{
    int n, m, r, s, u, v;
    read(a, n, m);
    read(b, r, s);
    read(c, u, v);
    if (m != s || n != u || r != v)
    {
        puts("INVALID");
        return 0;
    }
    printf("%d %d\n", n, r);
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= r; ++j)
        {
            long long t = -c[i][j];
            for (int k = 1; k <= m; ++k)
                t += a[i][k] * b[j][k];
            printf("%lld%c", t, j == r ? '\n' : ' ');
        }
    }
}
