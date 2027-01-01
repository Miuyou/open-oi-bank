#include <bits/stdc++.h>
using namespace std;
int w[20];
double f[1 << 19];
int main()
{
    int n, k, r, red = 0;
    cin >> n >> k >> r;
    for (int i = 0; i < n; ++i)
    {
        int c;
        cin >> w[i] >> c;
        if (c)
            red |= 1 << i;
    }
    f[0] = 1;
    double ans = 0;
    for (int s = 0; s < (1 << n); ++s)
    {
        int t = __builtin_popcount(s);
        if (t == k && __builtin_popcount(s & red) == r)
            ans += f[s];
        if (t >= k)
            continue;
        long long sum = 0;
        for (int i = 0; i < n; ++i)
            if (!(s >> i & 1))
                sum += w[i];
        for (int i = 0; i < n; ++i)
        {
            if (!(s >> i & 1))
                f[s | 1 << i] += f[s] * w[i] / sum;
        }
    }
    printf("%.12f\n", ans);
}
