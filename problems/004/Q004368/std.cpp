#include <bits/stdc++.h>
using namespace std;
const int N = 305;
const int mod = 1000000007;
const long long inf = 1LL << 60;
struct Node
{
    long long cost;
    int cnt;
} f[2][N][N];
int c[N], lx[N], rx[N], ly[N], ry[N];
void update(Node &a, Node b)
{
    if (a.cost > b.cost)
        a = b;
    else if (a.cost == b.cost)
        a.cnt = (a.cnt + b.cnt) % mod;
}
int main()
{
    int n, m, u = 0;
    cin >> n >> m;
    for (int i = 1; i < n; ++i)
        cin >> c[i];
    for (int i = 1; i <= n; ++i)
        rx[i] = ry[i] = n;
    while (m--)
    {
        int l, r, d;
        cin >> l >> r >> d;
        if (d == 1)
            rx[r] = min(rx[r], l - 1);
        if (d == 2)
            lx[r] = max(lx[r], l), ry[r] = min(ry[r], l - 1);
        if (d == 3)
            ly[r] = max(ly[r], l);
    }
    f[0][0][0] = {0, 3};
    Node ans = {inf, 0};
    for (int r = 1; r <= n; ++r)
    {
        for (int x = 0; x <= r; ++x)
            fill(f[u ^ 1][x], f[u ^ 1][x] + x + 1, Node{inf, 0});
        for (int x = lx[r]; x <= min(r - 1, rx[r]); ++x)
        {
            for (int y = ly[r]; y <= min(x, ry[r]); ++y)
            {
                Node v = f[u][x][y];
                if (v.cost == inf)
                    continue;
                if (r == n)
                {
                    update(ans, v);
                    continue;
                }
                update(f[u ^ 1][x][y], v);
                v.cost += c[r];
                update(f[u ^ 1][r][y], v);
                update(f[u ^ 1][r][x], v);
            }
        }
        u ^= 1;
    }
    if (ans.cost == inf)
        cout << -1;
    else
        cout << ans.cost << " " << ans.cnt;
}
