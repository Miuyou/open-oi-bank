#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n[2], x[2][N], f[2][N][2];
int get(int b, int v)
{
    int p = lower_bound(x[b] + 1, x[b] + n[b] + 1, v) - x[b];
    return p > n[b] ? 0 : p;
}
int main()
{
    int d;
    cin >> n[0] >> n[1] >> d;
    for (int b = 0; b < 2; ++b)
        for (int i = 1; i <= n[b]; ++i)
            cin >> x[b][i];
    int p[2] = {n[0], n[1]};
    while (p[0] || p[1])
    {
        int b = !p[0] || (p[1] && x[1][p[1]] > x[0][p[0]]);
        int u = p[b]--, t = x[b][u] + d;
        int v = get(1 - b, t), w = get(b, t);
        f[b][u][0] = 1 + f[1 - b][v][0];
        f[b][u][1] = 1 + max(f[1 - b][v][1], f[b][w][0]);
    }
    cout << max(f[0][1][1], f[1][1][1]);
}
