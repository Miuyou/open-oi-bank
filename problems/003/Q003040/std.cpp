#include <bits/stdc++.h>
using namespace std;
int phi(int n)
{
    int ans = n;
    for (int i = 2; i <= n / i; ++i)
    {
        if (n % i)
            continue;
        ans -= ans / i;
        while (n % i == 0)
            n /= i;
    }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int main()
{
    int m, q;
    cin >> m >> q;
    int t = phi(m);
    while (q--)
    {
        int a;
        scanf("%d", &a);
        printf("%lld\n", 1LL * (a - 1) * t / 2);
    }
}
