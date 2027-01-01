#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long m, x = 1, y;
    cin >> n >> m >> y;
    y = (y % m + m) % m;
    printf("%lld", y);
    for (int i = 2; i <= n; ++i)
    {
        long long a, b, c;
        scanf("%lld%lld%lld", &a, &b, &c);
        long long z = (a * y % m - b * c % m * x % m + 2 * m) % m;
        printf(" %lld", z);
        x = y;
        y = z;
    }
    puts("");
}
