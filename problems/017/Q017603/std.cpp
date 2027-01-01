#include <bits/stdc++.h>
using namespace std;
const int N = 3010, mod = 998244353;
struct node
{
    long long s;
    int c;
    void add(long long v, int x)
    {
        if (v > s)
        {
            s = v;
            c = x;
        }
        else if (v == s)
            c = (c + x) % mod;
    }
} f[2][N][2];
int w[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> w[i];
    node ans = {-1, 0};
    for (int b = 0; b <= 1 && b <= k; ++b)
    {
        for (int j = 0; j <= k; ++j)
            for (int t = 0; t < 2; ++t)
                f[0][j][t] = {-1, 0};
        f[0][b][b] = {0, 1};
        int p = 0;
        for (int i = 1; i < n; ++i)
        {
            for (int j = 0; j <= k; ++j)
                for (int t = 0; t < 2; ++t)
                    f[p ^ 1][j][t] = {-1, 0};
            for (int j = 0; j <= k; ++j)
            {
                for (int t = 0; t < 2; ++t)
                {
                    node x = f[p][j][t];
                    if (x.s < 0)
                        continue;
                    for (int u = 0; u < 2 && j + u <= k; ++u)
                        f[p ^ 1][j + u][u].add(x.s + (t != u ? w[i] : 0), x.c);
                }
            }
            p ^= 1;
        }
        for (int t = 0; t < 2; ++t)
        {
            node x = f[p][k][t];
            if (x.s >= 0)
                ans.add(x.s + (t != b ? w[n] : 0), x.c);
        }
    }
    cout << ans.s << " " << ans.c;
}
