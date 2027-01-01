#include <bits/stdc++.h>
using namespace std;
int get(long long x)
{
    int t = 0;
    for (long long i = 2; i * i <= x; ++i)
        while (x % i == 0)
        {
            x /= i;
            ++t;
        }
    return t + (x > 1);
}
int main()
{
    long long a, b;
    int k;
    cin >> a >> b >> k;
    if (a < b)
        swap(a, b);
    bool ok;
    if (k == 0)
        ok = a == b;
    else if (k == 1)
        ok = a != b && a % b == 0;
    else
        ok = k <= get(a) + get(b);
    puts(ok ? "YES" : "NO");
}
