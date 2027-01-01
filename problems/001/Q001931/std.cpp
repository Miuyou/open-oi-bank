#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int ans = 1;
    for (long long p = 2; p <= n / p; ++p)
    {
        if (n % p)
            continue;
        int e = 0;
        while (n % p == 0)
        {
            n /= p;
            ++e;
        }
        int cnt = 0;
        for (int v = 0; 3 * v <= e; ++v)
            if ((e - 3 * v) % 2 == 0)
                ++cnt;
        ans *= cnt;
    }
    cout << (n == 1 ? ans : 0);
}
