#include <bits/stdc++.h>
using namespace std;
long long a, b, ans;
void work(long long p)
{
    long long x = a;
    while (x % b == 0)
        x /= p;
    ans = max(ans, x);
}
int main()
{
    cin >> a >> b;
    if (a % b)
    {
        cout << a;
        return 0;
    }
    long long x = b;
    for (long long i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            work(i);
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        work(x);
    cout << ans;
}
