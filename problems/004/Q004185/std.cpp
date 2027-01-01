#include <bits/stdc++.h>
using namespace std;
long long f[5010];
int main()
{
    int n, k, r, m;
    cin >> n >> k >> r >> m;
    if (k < r)
    {
        cout << 0;
        return 0;
    }
    f[r] = 1 % m;
    for (int i = r + 1; i <= n; ++i)
    {
        for (int j = min(k, i); j >= 1; --j)
            f[j] = (j * f[j] + f[j - 1]) % m;
        f[0] = 0;
    }
    cout << f[k];
}
