#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long x, y;
    cin >> x >> y;
    long long d = x - y, p = 0;
    for (long long i = 2; i * i <= d; ++i)
        if (d % i == 0)
        {
            p = i;
            while (d % i == 0)
                d /= i;
        }
    if (d > 1)
        p = d;
    if (!p)
        cout << -1;
    else
        cout << (x - y) / p << " " << p;
}
