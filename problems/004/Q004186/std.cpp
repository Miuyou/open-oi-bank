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
        int l;
        cin >> l;
        for (int j = k; j >= 1; --j)
            f[j] = (f[j - 1] + max(0, j - i + l) * f[j]) % m;
        f[0] = 0;
    }
    cout << f[k] << "\n";
}
