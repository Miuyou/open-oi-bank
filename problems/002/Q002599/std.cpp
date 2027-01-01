#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main()
{
    ll n;
    int q;
    cin >> n >> q;
    while (q--)
    {
        ll x, y;
        scanf("%lld%lld", &x, &y);
        if (x > y)
        {
            puts("0 0");
            continue;
        }
        while (y - (y & -y) >= x)
            y -= y & -y;
        printf("%lld %lld\n", y, y & -y);
    }
}
