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
int solve(int n, int b, int a, int d)
{
    if (n % d)
        return 0;
    int g = gcd(d, b);
    if (a % g || gcd(a / g, b / g) != 1)
        return 0;
    return phi(n / d) / phi(b / g);
}
int main()
{
    int q;
    cin >> q;
    while (q--)
    {
        int n, b, a, d;
        cin >> n >> b >> a >> d;
        cout << solve(n, b, a, d) << '\n';
    }
}
