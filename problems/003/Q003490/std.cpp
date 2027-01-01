#include <bits/stdc++.h>
using namespace std;
double p[255], f[255];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        p[i] = x / 100.0;
    }
    double ans = 0;
    for (int k = 1; k <= n; ++k)
    {
        for (int j = 0; j < k; ++j)
            f[j] = 0;
        f[0] = 1;
        for (int i = 1; i <= n; ++i)
        {
            double sum = 0;
            for (int j = 0; j < k; ++j)
                sum += f[j];
            ans += f[k - 1] * p[i];
            for (int j = k - 1; j; --j)
                f[j] = f[j - 1] * p[i];
            f[0] = sum * (1 - p[i]);
        }
    }
    printf("%.12f\n", ans);
}
