#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k;
    cin >> n >> k;
    long long sum = n, mx = n, x = n;
    while (x > k)
    {
        x = (x + 1) / 2;
        mx += x;
    }
    for (long long t = 1;; t *= 2)
    {
        long long y = n / t;
        if (y > k)
            sum += n;
        else
        {
            if (y == k)
                sum += n % t * (k + 1);
            break;
        }
    }
    cout << sum << " " << mx;
}
