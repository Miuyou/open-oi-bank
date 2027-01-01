#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007, N = 52;
const long long inf = 1LL << 60;
int n;
struct Cell
{
    long long cost = inf, ways = 0;
    void add(long long w, long long c)
    {
        if (w < cost)
        {
            cost = w;
            ways = c;
        }
        else if (w == cost)
            ways = (ways + c) % mod;
    }
};
struct Matrix
{
    Cell a[N][N];
    Matrix operator*(const Matrix &b) const
    {
        Matrix c;
        for (int i = 1; i <= n; ++i)
            for (int k = 1; k <= n; ++k)
            {
                Cell x = a[i][k];
                if (x.cost == inf)
                    continue;
                for (int j = 1; j <= n; ++j)
                {
                    Cell y = b.a[k][j];
                    if (y.cost < inf)
                        c.a[i][j].add(x.cost + y.cost, x.ways * y.ways % mod);
                }
            }
        return c;
    }
};
int main()
{
    int m, s, t;
    long long k;
    cin >> n >> m >> k >> s >> t;
    Matrix a, f;
    while (m--)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        a.a[u][v].add(w, 1);
    }
    for (int i = 1; i <= n; ++i)
        f.a[i][i].add(0, 1);
    while (k)
    {
        if (k & 1)
            f = f * a;
        a = a * a;
        k >>= 1;
    }
    Cell ans = f.a[s][t];
    if (ans.cost == inf)
        cout << "NONE";
    else
        cout << ans.cost << " " << ans.ways;
}
