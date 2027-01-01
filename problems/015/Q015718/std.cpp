#include <bits/stdc++.h>
using namespace std;
const int N = 1210;
bitset<N> reach[N];
bool valid(int a, int b, int c)
{
    if (c == 0)
        return a == b;
    if (c == 1)
        return a != b;
    if (c == 2)
        return !a || !b;
    return a || b;
}
int main()
{
    int n, m, q;
    cin >> n >> m >> q;
    for (int i = 0; i < 2 * n; ++i)
        reach[i].set(i);
    while (m--)
    {
        int u, v, c;
        cin >> u >> v >> c;
        for (int i = 0; i < 2; ++i)
        {
            for (int j = 0; j < 2; ++j)
            {
                if (valid(i, j, c))
                    continue;
                int a = 2 * (u - 1) + i, b = 2 * (v - 1) + j;
                reach[a].set(b ^ 1);
                reach[b].set(a ^ 1);
            }
        }
    }
    for (int k = 0; k < 2 * n; ++k)
    {
        for (int i = 0; i < 2 * n; ++i)
            if (reach[i][k])
                reach[i] |= reach[k];
    }
    bool ok = true;
    for (int i = 0; i < 2 * n; i += 2)
    {
        if (reach[i][i + 1] && reach[i + 1][i])
            ok = false;
    }
    while (q--)
    {
        int x, y;
        cin >> x >> y;
        int ans = 0;
        for (int i = 0; i < 2; ++i)
        {
            for (int j = 0; j < 2; ++j)
            {
                int a = 2 * (x - 1) + i, b = 2 * (y - 1) + j;
                if (ok && !reach[a][a ^ 1] && !reach[b][b ^ 1] && !reach[a][b ^ 1])
                    ++ans;
            }
        }
        cout << ans << "\n";
    }
}
