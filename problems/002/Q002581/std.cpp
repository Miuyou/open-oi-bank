#include <bits/stdc++.h>
using namespace std;
const int N = 1000000 + 10;
long long b[N];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; ++i)
        scanf("%lld", &b[i]);
    for (int i = n; i >= 1; --i)
    {
        int j = i + (i & -i);
        if (j <= n)
            b[j] -= b[i];
    }
    for (int i = 1; i <= n; ++i)
    {
        if (b[i] < 0)
        {
            printf("-1 %d", i);
            return 0;
        }
    }
    for (int i = 1; i <= n; ++i)
        printf("%lld ", b[i]);
}
