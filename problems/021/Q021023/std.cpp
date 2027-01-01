#include <bits/stdc++.h>
using namespace std;
const int N = 500010;
int x[N], y[N];
int main()
{
    int n, m, p;
    long long s;
    cin >> n >> m >> p >> s;
    for (int i = 1; i <= n; ++i)
        cin >> x[i];
    for (int j = 1; j <= m; ++j)
        cin >> y[j];
    int u = m, v = m;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        while (u && 1LL * x[i] * y[u] >= s)
            --u;
        while (v && x[i] + y[v] > p)
            --v;
        ans += max(0, v - u);
    }
    cout << ans;
}
