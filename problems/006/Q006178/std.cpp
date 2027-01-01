#include <bits/stdc++.h>
using namespace std;
long long power(long long a, long long b, long long m)
{
    long long ans = 1 % m;
    for (a %= m; b; b >>= 1)
    {
        if (b & 1)
            ans = ans * a % m;
        a = a * a % m;
    }
    return ans;
}
int main()
{
    int p, n;
    cin >> p >> n;
    int x = p - 1;
    vector<int> f;
    for (int i = 2; i * i <= x; ++i)
        if (x % i == 0)
        {
            f.push_back(i);
            while (x % i == 0)
                x /= i;
        }
    if (x > 1)
        f.push_back(x);
    for (int i = 1, a; i <= n; ++i)
    {
        cin >> a;
        bool ok = 1;
        for (int d : f)
            if (power(a, (p - 1) / d, p) == 1)
            {
                ok = 0;
                break;
            }
        cout << ok;
    }
}
