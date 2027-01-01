#include <bits/stdc++.h>
using namespace std;
const int N = 200000 + 10;
long long q[N];
int main()
{
    int n;
    long long u;
    cin >> n >> u;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &q[i]);
    if (n > 1 && q[n] == 1)
    {
        puts("0");
        return 0;
    }
    long long x = 1, y = 0;
    for (int i = n; i; --i)
    {
        if (q[i] > (u - y) / x)
        {
            puts("0");
            return 0;
        }
        long long t = q[i] * x + y;
        y = x;
        x = t;
    }
    cout << u / x;
}
