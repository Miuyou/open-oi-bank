#include <bits/stdc++.h>
using namespace std;
long long sum(long long x)
{
    return x * (x + 1) / 2;
}
long long capped(long long x, long long h)
{
    return sum(x) - sum(max(0LL, x - h));
}
int main()
{
    int T;
    cin >> T;
    while (T--)
    {
        long long n, k, h;
        cin >> n >> k >> h;
        if (!k)
        {
            cout << "0 0 0 0 0\n";
            continue;
        }
        cout << n - k + 1 << " " << n << " " << n << " " << sum(n) - sum(n - k) << " "
             << capped(n, h) - capped(n - k, h) << "\n";
    }
}
