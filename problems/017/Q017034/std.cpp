#include <bits/stdc++.h>
using namespace std;
const long long inf = 1LL << 60;
long long f[200010][3];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0][1] = f[0][2] = -inf;
    for (int i = 1; i <= n; ++i)
    {
        int w[3], d;
        cin >> w[0] >> w[1] >> w[2] >> d;
        fill(f[i], f[i] + 3, -inf);
        for (int t = 0; t < 3; ++t)
        {
            if (f[i - 1][t] == -inf)
                continue;
            int u = (t + d) % 3;
            f[i][t] = max(f[i][t], f[i - 1][t]);
            f[i][u] = max(f[i][u], f[i - 1][t] + w[t]);
        }
    }
    if (f[n][k] == -inf)
        cout << "NONE";
    else
        cout << f[n][k];
}
