#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, ans = 0;
    long long a, g = 0, x;
    cin >> n >> a;
    for (int i = 2; i <= n; ++i)
    {
        cin >> x;
        g = gcd(g, x - a);
    }
    for (long long i = 1; i * i <= g; ++i)
        if (g % i == 0)
            ans += 1 + (i * i != g);
    cout << ans - 1;
}
