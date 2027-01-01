#include <bits/stdc++.h>
using namespace std;
int f[5010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    f[0] = 1 % m;
    for (int i = 1; i <= n - k + 1; ++i)
        for (int j = min(i, k); j; --j)
            f[j] = (f[j] + f[j - 1]) % m;
    long long one = k >= 2 ? 1LL * (k - 1) * f[k - 1] % m : 0;
    cout << f[k] << " " << one << "\n";
}
