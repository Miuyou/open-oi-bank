#include <bits/stdc++.h>
using namespace std;
const int N = 5000 + 10;
int x[N], y[N], c[N];
long long d[N];
bool vis[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        cin >> x[i] >> y[i] >> c[i];
        d[i] = 1LL << 60;
    }
    d[1] = 0;
    for (int t = 1; t <= n; ++t)
    {
        int u = 0;
        for (int i = 1; i <= n; ++i)
        {
            if (!vis[i] && (!u || d[i] < d[u]))
                u = i;
        }
        vis[u] = true;
        for (int i = 1; i <= n; ++i)
        {
            long long k = abs(x[u] - x[i]) + abs(y[u] - y[i]);
            d[i] = min(d[i], d[u] + c[u] * k * k);
        }
    }
    for (int i = 1; i <= n; ++i)
        cout << d[i] << " ";
}
