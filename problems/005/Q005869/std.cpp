#include <bits/stdc++.h>
using namespace std;
int main()
{
    int a, b;
    cin >> a >> b;
    int n = gcd(a, b);
    long long cnt = 1, sum = 1;
    for (int i = 2; i <= n / i; ++i)
        if (n % i == 0)
        {
            long long p = 1, s = 1;
            int t = 0;
            while (n % i == 0)
            {
                n /= i;
                p *= i;
                s += 2 * p;
                ++t;
            }
            cnt *= 2 * t + 1;
            sum *= s;
        }
    if (n > 1)
    {
        cnt *= 3;
        sum *= 2LL * n + 1;
    }
    cout << (cnt - 1) / 2 << " " << (sum - 1) / 2;
}
