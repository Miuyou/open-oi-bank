#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long k, t = 1;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        long long x;
        cin >> x;
        t = lcm(t, gcd(x, k));
        if (t == k)
        {
            cout << i;
            return 0;
        }
    }
    puts("-1");
}
