#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int n, a[N], c[N];
long long g[N];
long long solve(int i, int x)
{
    if (i > n)
        return 0;
    long long ans = c[i] + solve(i * 2, x) + solve(i * 2 + 1, x);
    if (a[i] >= x)
        ans = min(ans, g[i]);
    return ans;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    for (int i = 1; i <= n; ++i)
        cin >> c[i];
    for (int i = n; i >= 1; --i)
        g[i] = solve(i * 2, a[i]) + solve(i * 2 + 1, a[i]);
    cout << solve(1, 0) << "\n";
}
