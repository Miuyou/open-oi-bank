#include <bits/stdc++.h>
using namespace std;
const int N = 100010;
const long long inf = 1LL << 60;
long long f[N];
int main()
{
    int n, p, sum = 0;
    cin >> n >> p;
    fill(f + 1, f + N, inf);
    for (int i = 1; i <= n; ++i)
    {
        int v;
        long long t;
        cin >> v >> t;
        sum += v;
        for (int j = sum; j >= v; --j)
            f[j] = min(f[j], f[j - v] + t);
    }
    int ans = 0;
    for (int j = p; j <= sum; ++j)
    {
        if (f[j] == inf)
            continue;
        if (!ans || j * f[ans] >= ans * f[j])
            ans = j;
    }
    if (ans)
        cout << ans << " " << f[ans];
    else
        cout << -1;
}
