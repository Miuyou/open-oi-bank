#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int f[5010];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int d;
        cin >> d;
        int c = min(d, n - i);
        for (int j = k; j >= 1; --j)
            f[j] = (f[j] + 1LL * c * f[j - 1]) % mod;
    }
    cout << f[k];
}
