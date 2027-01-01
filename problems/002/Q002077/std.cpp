#include <bits/stdc++.h>
using namespace std;
const int N = 31630;
long long low[N], high[N];
int main()
{
    int q, a, m, v, e, d;
    cin >> q >> a >> m >> v >> e >> d;
    int b = 1;
    while (1LL * b * b < v)
        ++b;
    low[0] = high[0] = 1 % m;
    for (int i = 1; i <= b; ++i)
        low[i] = low[i - 1] * a % m;
    for (int i = 1; i < b; ++i)
        high[i] = high[i - 1] * low[b] % m;
    long long ans = 0;
    for (int i = 1; i <= q; ++i)
    {
        long long y = low[e % b] * high[e / b] % m;
        ans += y;
        e = (y + e + d) % v;
    }
    cout << ans;
}
