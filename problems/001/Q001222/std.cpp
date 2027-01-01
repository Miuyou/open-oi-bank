#include <bits/stdc++.h>
using namespace std;
int main()
{
    const long long inf = 1LL << 60;
    long long f[2] = {inf, inf}, g[2] = {inf, inf}, h = inf;
    int n;
    cin >> n;
    while (n--)
    {
        int a, b, c;
        long long w;
        cin >> a >> b >> c >> w;
        if (!a)
            f[c] = min(f[c], w);
        else if (!b)
            g[c] = min(g[c], w);
        else
            h = min(h, w);
    }
    long long ans = min(f[0] + g[1], f[1] + g[0]) + h;
    cout << (ans >= inf ? -1 : ans);
}
