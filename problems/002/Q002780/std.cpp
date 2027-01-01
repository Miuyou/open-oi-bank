#include <bits/stdc++.h>
using namespace std;
const int N = 3000 + 10;
const int M = 20000 + 10;
const long long inf = 1LL << 60;
int x[M], y[M], w[M];
long long d[N], a[N];
int main()
{
    int n, m, k;
    cin >> n >> m >> k;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i];
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    for (int i = 1; i <= k; ++i)
    {
        copy(d + 1, d + n + 1, a + 1);
        for (int j = 1; j <= m; ++j)
        {
            if (a[x[j]] == inf)
                continue;
            d[y[j]] = min(d[y[j]], a[x[j]] + w[j]);
        }
    }
    if (d[n] == inf)
        cout << "IMPOSSIBLE";
    else
        cout << d[n];
}
