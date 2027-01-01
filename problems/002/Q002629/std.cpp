#include <bits/stdc++.h>
using namespace std;
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        long long n, ans = 0;
        scanf("%lld", &n);
        while (n > 1)
        {
            n /= 2;
            ans += n;
        }
        printf("%lld\n", ans);
    }
}
