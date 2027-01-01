#include <bits/stdc++.h>
using namespace std;
const int mod = 1000000007;
int main()
{
    int h;
    string a;
    cin >> h >> a;
    int p = h, best = h, first = 0, cnt = 1;
    long long x = 1;
    for (int i = 1; i <= h; ++i)
        x = x * 2 % mod;
    long long sum = x;
    for (int i = 1; i <= h; ++i)
    {
        if (a[i - 1] == '1')
        {
            --p;
            if (x % 2)
                x += mod;
            x /= 2;
        }
        else if (a[i - 1] == '4')
        {
            ++p;
            x = x * 2 % mod;
        }
        sum = (sum + x) % mod;
        if (p > best)
        {
            best = p;
            first = i;
            cnt = 0;
        }
        if (p == best)
            ++cnt;
    }
    cout << sum << " " << first << " " << cnt;
}
