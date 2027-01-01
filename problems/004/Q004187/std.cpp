#include <bits/stdc++.h>
using namespace std;
long long f[5010];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    f[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        for (int j = min(k, i); j >= 1; --j)
            f[j] = ((i - 1 + j) * f[j] + f[j - 1]) % m;
        f[0] = 0;
    }
    cout << f[k] << "\n";
}
