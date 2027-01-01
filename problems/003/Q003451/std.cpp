#include <bits/stdc++.h>
using namespace std;
double f[3005];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int p;
        cin >> p;
        double q = p / 100.0;
        for (int j = k; j; --j)
            f[j] = f[j] * (1 - q) + f[j - 1] * q;
        f[0] *= 1 - q;
    }
    printf("%.12f\n", f[k]);
}
