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
    int q;
    cin >> q;
    while (q--)
    {
        int a, b;
        cin >> a >> b;
        int g = gcd(a, b);
        cout << 1LL * (phi(a) / phi(g)) * phi(b) * g << '\n';
    }
}
