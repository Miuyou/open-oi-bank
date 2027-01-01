#include <bits/stdc++.h>
using namespace std;
const int N = 1500 + 10;
long long f[N][N];
int n, m;
void add(int x, int y, int v)
{
    for (int i = x; i <= n; i += i & -i)
    {
        for (int j = y; j <= m; j += j & -j)
            f[i][j] += v;
    }
}
long long sum(int x, int y)
{
    long long s = 0;
    for (int i = x; i; i -= i & -i)
    {
        for (int j = y; j; j -= j & -j)
            s += f[i][j];
    }
    return s;
}
long long query(int a, int b, int c, int d)
{
    if (a > c || b > d)
        return 0;
    return sum(c, d) - sum(a - 1, d) - sum(c, b - 1) + sum(a - 1, b - 1);
}
int main()
{
    int q;
    cin >> n >> m >> q;
    while (q--)
    {
        int op, a, b, c, d;
        scanf("%d%d%d%d", &op, &a, &b, &c);
        if (op == 1)
            add(a, b, c);
        else
        {
            scanf("%d", &d);
            printf("%lld\n", query(a, b, c, d) - query(a + 1, b + 1, c - 1, d - 1));
        }
    }
}
