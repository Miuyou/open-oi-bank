#include <bits/stdc++.h>
using namespace std;
const int N = 85;
int f[2][N];
int main()
{
    int n, c, u = 0;
    cin >> n >> c;
    int b = c + 20;
    fill(f[0], f[0] + 2 * b + 1, -1);
    f[0][b] = 0;
    for (int i = 1; i <= n; ++i)
    {
        char s;
        int a;
        cin >> s >> a;
        fill(f[u ^ 1], f[u ^ 1] + 2 * b + 1, -1);
        for (int d = -b; d <= b; ++d)
        {
            int old = f[u][d + b];
            if (old < 0)
                continue;
            for (int j = 0; j < 2; ++j)
            {
                if ((s == 'L' && j) || (s == 'R' && !j))
                    continue;
                int x = min(d, c) + (j ? 0 : a);
                int y = min(0, d + c) + (j ? a : 0);
                int t = x - y + b;
                f[u ^ 1][t] = max(f[u ^ 1][t], old + y);
            }
        }
        u ^= 1;
    }
    int ans = 0;
    for (int d = -b; d <= b; ++d)
        ans = max(ans, f[u][d + b] + min(d, 0));
    cout << ans;
}
