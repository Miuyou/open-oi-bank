#include <bits/stdc++.h>
using namespace std;
long long d[1000010];
int c[1000010];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        ++c[x];
    }
    d[0] = 1 % m;
    for (int i = 2; i <= n; ++i)
        d[i] = (i - 1) * (d[i - 1] + d[i - 2]) % m;
    long long a = 1 % m, b = 0;
    for (int i = 1; i <= n; ++i)
        if (c[i])
        {
            int t = c[i];
            b = (b * d[t] + a * t % m * d[t - 1]) % m;
            a = a * d[t] % m;
        }
    cout << a << " " << b << "\n";
}
