#include <bits/stdc++.h>
using namespace std;
int sum(long long x)
{
    int ans = 0;
    while (x)
    {
        ans += x % 10;
        x /= 10;
    }
    return ans;
}
int main()
{
    long long n, x, p = 1;
    int s;
    cin >> n >> s;
    x = n;
    while (sum(x) > s)
    {
        x += ((10 - x / p % 10) % 10) * p;
        if (sum(x) <= s)
            break;
        p *= 10;
    }
    cout << x - n;
}
