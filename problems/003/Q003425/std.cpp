#include <bits/stdc++.h>
using namespace std;
long long f[5005];
int main()
{
    int n, k, m;
    cin >> n >> k >> m;
    f[0] = 1 % m;
    for (int i = 1; i <= n; ++i)
    {
        int w;
        cin >> w;
        for (int j = min(k, i - 1); j >= 0; --j)
        {
            f[j] *= j + w;
            if (j)
                f[j] += (i - j) * f[j - 1];
            f[j] %= m;
        }
    }
    cout << f[k];
}
