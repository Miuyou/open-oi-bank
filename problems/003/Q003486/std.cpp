#include <bits/stdc++.h>
using namespace std;
long double f[1 << 18];
int w[20];
int main()
{
    int n;
    cin >> n;
    long long sum = 0;
    for (int i = 0; i < n; ++i)
    {
        cin >> w[i];
        sum += w[i];
    }
    for (int s = (1 << n) - 2; s >= 0; --s)
    {
        long double x = sum;
        long long a = 0;
        for (int i = 0; i < n; ++i)
        {
            if (s >> i & 1)
                continue;
            a += w[i];
            x += w[i] * f[s | (1 << i)];
        }
        f[s] = x / a;
    }
    printf("%.12Lf\n", f[0]);
}
