#include <bits/stdc++.h>
using namespace std;
long long f[2][2010];
int main()
{
    int n, m;
    cin >> n >> m;
    fill(f[0] + 1, f[0] + m + 1, -(1LL << 60));
    for (int i = 1; i <= n; ++i)
    {
        long long a, c, k;
        cin >> a >> c >> k;
        int t = i % 2;
        long long best = f[1 - t][0];
        for (int j = 0; j <= m; ++j)
        {
            best = max(best, f[1 - t][j] + j * c);
            f[t][j] = best + j * (k * a - c);
        }
    }
    cout << *max_element(f[n % 2], f[n % 2] + m + 1);
}
