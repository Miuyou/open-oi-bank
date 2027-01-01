#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    int k = 0, cnt = 0;
    for (long long i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            int e = 0;
            while (n % i == 0)
            {
                n /= i;
                ++e;
            }
            if (e > k)
            {
                k = e;
                cnt = 0;
            }
            if (e == k)
                ++cnt;
        }
    if (k <= 1)
        cout << "1 1";
    else
        cout << k << " " << (1 << cnt) - 1;
}
