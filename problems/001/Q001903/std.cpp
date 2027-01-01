#include <bits/stdc++.h>
using namespace std;
long long f[7];
int main()
{
    int n, k;
    cin >> n >> k;
    f[0] = 1;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        for (int j = min(k, i); j; --j)
            f[j] = gcd(f[j], x * f[j - 1]);
    }
    cout << f[k];
}
