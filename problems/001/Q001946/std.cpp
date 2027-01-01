#include <bits/stdc++.h>
using namespace std;
int fac[5] = {1, 1, 2, 1, 4};
int pw[4] = {1, 2, 4, 3};
int get(long long n)
{
    if (n < 2)
        return 1;
    int ans = 1;
    while (n)
    {
        ans = ans * fac[n % 5] * pw[n / 5 % 4] % 5;
        n /= 5;
    }
    return ans % 2 ? ans + 5 : ans;
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n;
        scanf("%lld", &n);
        printf("%d\n", get(n));
    }
}
