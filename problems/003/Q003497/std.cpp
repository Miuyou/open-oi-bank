#include <bits/stdc++.h>
using namespace std;
int v[1505], p[1505];
double f[1505];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        cin >> v[i] >> p[i];
    for (int i = n; i; --i)
    {
        double q = p[i] / 100.0;
        for (int j = 0; j <= k; ++j)
        {
            double b = j ? max(f[j], f[j - 1]) : f[j];
            f[j] = q * (v[i] + f[j]) + (1 - q) * b;
        }
    }
    printf("%.12f\n", f[k]);
}
