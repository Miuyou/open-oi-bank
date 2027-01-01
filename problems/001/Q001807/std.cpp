#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int x[N], y[N], d[N];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; ++i)
    {
        cin >> x[i] >> y[i];
        d[x[i]]++;
        d[y[i]]++;
    }
    long long ans = 0;
    for (int i = 1; i <= m; ++i)
        ans += 2LL * (d[x[i]] - 1) * (d[y[i]] - 1);
    cout << ans;
}
