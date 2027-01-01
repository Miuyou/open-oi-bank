#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll ask(int r, int c, int n, int x, int y, int u, int v, ll b)
{
    if (u == x && v == y)
        return 0;
    int h = n / 2;
    int i = 2 * (x >= r + h) + (y >= c + h);
    int j = 2 * (u >= r + h) + (v >= c + h);
    if (i != j)
    {
        x = r + h - 1 + j / 2;
        y = c + h - 1 + j % 2;
        if (u == x && v == y)
            return b;
    }
    ll size = (1LL * h * h - 1) / 3;
    return ask(r + j / 2 * h, c + j % 2 * h, h, x, y, u, v, b + 1 + j * size);
}
int main()
{
    int n, x, y, q;
    cin >> n >> x >> y >> q;
    while (q--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        printf("%lld\n", ask(1, 1, n, x, y, u, v, 1));
    }
}
