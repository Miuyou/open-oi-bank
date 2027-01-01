#include <bits/stdc++.h>
using namespace std;
const int N = 100010, H = 17;
int up[H][N];
long long need[H][N], delta[H][N];
int main()
{
    int n, q;
    cin >> n >> q;
    for (int i = 2; i <= n; ++i)
    {
        int a, b;
        cin >> up[0][i] >> a >> b;
        need[0][i] = a;
        delta[0][i] = b - a;
    }
    for (int j = 1; j < H; ++j)
    {
        for (int i = 1; i <= n; ++i)
        {
            int v = up[j - 1][i];
            if (!v || !up[j - 1][v])
                continue;
            up[j][i] = up[j - 1][v];
            need[j][i] = max(need[j - 1][i], need[j - 1][v] - delta[j - 1][i]);
            delta[j][i] = delta[j - 1][i] + delta[j - 1][v];
        }
    }
    while (q--)
    {
        int x;
        long long t;
        cin >> x >> t;
        for (int j = H - 1; j >= 0; --j)
        {
            if (up[j][x] && t >= need[j][x])
            {
                t += delta[j][x];
                x = up[j][x];
            }
        }
        cout << x << " " << t << "\n";
    }
}
