#include <bits/stdc++.h>
using namespace std;
double f[2005];
int main()
{
    int n, t, k;
    cin >> n >> t >> k;
    if (k > n || k > t)
    {
        cout << 0;
        return 0;
    }
    f[0] = 1;
    for (int i = 1; i <= t; ++i)
    {
        for (int j = k; j; --j)
            f[j] = (f[j] * j + f[j - 1] * (n - j + 1)) / n;
        f[0] = 0;
    }
    printf("%.12f\n", f[k]);
}
