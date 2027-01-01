#include <bits/stdc++.h>
using namespace std;
int a[41], b[41];
long long f[41];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> a[i] >> b[i];
    long long p = 1;
    for (int i = n; i; --i)
    {
        for (int j = k; j >= 0; --j)
        {
            long long v = 2 * (p * a[i] + f[j]);
            if (j)
                v = max(v, p * b[i] + f[j] + f[j - 1]);
            f[j] = v;
        }
        p *= 2;
    }
    cout << f[k];
}
