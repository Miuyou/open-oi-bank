#include <bits/stdc++.h>
using namespace std;
long long n;
long long get(long long p)
{
    long long x = n, t = 0;
    while (x)
    {
        x /= p;
        t += x;
    }
    return t;
}
int main()
{
    long long b;
    cin >> n >> b;
    long long ans = n;
    for (long long i = 2; i * i <= b; ++i)
        if (b % i == 0)
        {
            int c = 0;
            while (b % i == 0)
            {
                b /= i;
                ++c;
            }
            ans = min(ans, get(i) / c);
        }
    if (b > 1)
        ans = min(ans, get(b));
    cout << ans;
}
