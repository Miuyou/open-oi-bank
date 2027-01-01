#include <bits/stdc++.h>
using namespace std;
const int N = 200010, mod = 1000000007;
int a[N], b[N], f[2][3][2][2];
void add(int &x, int y)
{
    x = (x + y) % mod;
}
int main()
{
    int n, ans = 0;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    for (int c = 0; c < 3; ++c)
    {
        memset(f, 0, sizeof f);
        f[0][c][0][0] = 1;
        for (int i = 1; i <= n; ++i)
        {
            int t = i % 2;
            memset(f[t], 0, sizeof f[t]);
            for (int x = 0; x < 3; ++x)
                for (int p = 0; p < 2; ++p)
                    for (int q = 0; q < 2; ++q)
                    {
                        int w = f[1 - t][x][p][q];
                        add(f[t][x][0][q], w);
                        if (!p && x == b[i])
                            add(f[t][a[i]][1][q || i == 1], w);
                    }
        }
        for (int p = 0; p < 2; ++p)
            for (int q = 0; q < 2; ++q)
                if (!p || !q)
                    add(ans, f[n % 2][c][p][q]);
        add(ans, mod - 1);
    }
    cout << ans;
}
