#include <bits/stdc++.h>
using namespace std;
double f[100005];
long long pairs(long long x)
{
    return x * (x - 1) / 2;
}
int main()
{
    int n, s, k;
    cin >> n >> s >> k;
    long long d = pairs(n);
    for (int i = k - 1; i >= s; --i)
    {
        long long b = 1LL * i * (n - i);
        f[i] = (d + b * f[i + 1] + pairs(n - i) * f[i + 2]) / (d - pairs(i));
    }
    printf("%.12f\n", f[s]);
}
