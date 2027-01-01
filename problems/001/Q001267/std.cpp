#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, sum = 0;
    cin >> n;
    int cnt = 0;
    for (long long q = 1; q <= n / q; ++q)
    {
        if (n % q)
            continue;
        long long d = n / q - 1;
        if (d > q)
        {
            ++cnt;
            sum += d;
        }
    }
    cout << cnt << ' ' << sum;
}
