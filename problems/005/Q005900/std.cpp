#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    long long p = n;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            p = i;
            break;
        }
    cout << 1 + (n - p) / 2 << " " << p;
}
