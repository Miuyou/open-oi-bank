#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
int p[N];
int main()
{
    int n;
    long long t, d = 1;
    cin >> n >> t;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &p[i]);
    for (int i = 1; i <= n; ++i)
    {
        d /= gcd(d, p[i]);
        if (d > t / p[i])
        {
            puts("0");
            return 0;
        }
        d *= p[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (d / p[i] % 2 == 0)
        {
            puts("0");
            return 0;
        }
    }
    cout << (t / d + 1) / 2;
}
