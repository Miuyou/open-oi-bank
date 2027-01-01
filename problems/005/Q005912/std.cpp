#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    for (long long a = 2; a * a <= n; ++a)
        if (n % a == 0)
        {
            long long t = n / a;
            for (long long b = a + 1; b * b < t; ++b)
                if (t % b == 0)
                {
                    cout << a << " " << b << " " << t / b;
                    return 0;
                }
            break;
        }
    cout << -1;
}
