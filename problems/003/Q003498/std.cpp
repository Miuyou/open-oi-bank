#include <bits/stdc++.h>
using namespace std;
const int N = 1 << 13;
double p[N], q[N], f[N];
int main()
{
    int n;
    cin >> n;
    p[0] = q[0] = 1;
    for (int i = 0; i < n; ++i)
    {
        int a;
        cin >> a;
        double x = a / 100.0;
        for (int s = 0; s < (1 << i); ++s)
        {
            int t = s | 1 << i;
            p[t] = p[s] * x;
            q[t] = q[s] * (1 - x);
        }
    }
    for (int s = 1; s < (1 << n); ++s)
    {
        double sum = 1;
        for (int t = (s - 1) & s; t; t = (t - 1) & s)
            sum += f[t] * q[t] * p[s ^ t];
        f[s] = sum / (1 - q[s]);
    }
    printf("%.12f\n", f[(1 << n) - 1]);
}
