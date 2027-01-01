#include <bits/stdc++.h>
using namespace std;
const int N = 140 + 10;
const int M = 4000 + 10;
const long long inf = 1LL << 60;
int x[M], y[M], w[M];
long long d[2][N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    int ans = n + 1;
    for (int s = 1; s <= n; ++s)
    {
        fill(d[0] + 1, d[0] + n + 1, inf);
        d[0][s] = 0;
        for (int i = 1; i < ans; ++i)
        {
            int p = i & 1;
            fill(d[p] + 1, d[p] + n + 1, inf);
            for (int j = 1; j <= m; ++j)
            {
                long long pre = d[p ^ 1][x[j]];
                if (pre != inf)
                    d[p][y[j]] = min(d[p][y[j]], pre + w[j]);
            }
            if (d[p][s] < 0)
                ans = i;
        }
    }
    cout << (ans == n + 1 ? 0 : ans);
}
