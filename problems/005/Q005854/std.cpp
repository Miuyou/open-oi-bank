#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long a, b, k;
    cin >> a >> b >> k;
    while (a && b && k)
    {
        if (a >= b)
        {
            long long t = min(k, a / b);
            a -= t * b;
            k -= t;
        }
        else
        {
            long long t = min(k, (b - 1) / a);
            b -= t * a;
            k -= t;
        }
    }
    cout << a << " " << b;
}
