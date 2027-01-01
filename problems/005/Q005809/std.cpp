#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, ans = LLONG_MAX;
    cin >> n;
    for (int i = 1; i <= 9; ++i)
        for (int d = -9; d <= 9; ++d)
        {
            long long x = 0;
            for (int j = i; j >= 0 && j <= 9; j += d)
            {
                x = x * 10 + j;
                if (x >= n)
                {
                    ans = min(ans, x);
                    break;
                }
            }
        }
    cout << ans;
}
