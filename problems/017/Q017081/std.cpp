#include <bits/stdc++.h>
using namespace std;
const int N = 300010;
long long f[N], g[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int p, a, c;
        cin >> p >> a >> c;
        f[i] = max(f[i - 1], f[p] + a);
        g[i] = max({g[i - 1], g[p] + a, f[i - 1] + a - c});
    }
    cout << g[n];
}
