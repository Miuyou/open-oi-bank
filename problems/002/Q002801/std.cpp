#include <bits/stdc++.h>
using namespace std;
const int N = 2000 + 10;
const int M = 20000 + 10;
const long long inf = 1LL << 60;
int x[M], y[M], w[M], c[M];
long long d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
        cin >> x[i] >> y[i] >> w[i] >> c[i];
    fill(d + 1, d + n + 1, inf);
    d[1] = 0;
    for (int i = 1; i < n; ++i)
    {
        bool done = true;
        for (int j = 1; j <= m; ++j)
        {
            if (d[y[j]] == inf || d[x[j]] <= d[y[j]] + w[j])
                continue;
            d[x[j]] = d[y[j]] + w[j];
            done = false;
        }
        if (done)
            break;
    }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
    {
        if (x[i] == 1)
            ans += min((long long)c[i], d[y[i]] + w[i]);
    }
    cout << ans;
}
