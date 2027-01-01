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
    int p;
    cin >> p;
    int n = p - 1;
    vector<int> a;
    for (int i = 2; i * i <= n; ++i)
        if (n % i == 0)
        {
            a.push_back(i);
            while (n % i == 0)
                n /= i;
        }
    if (n > 1)
        a.push_back(n);
    for (int g = 1; g < p; ++g)
    {
        bool ok = 1;
        for (int x : a)
            if (power(g, (p - 1) / x, p) == 1)
            {
                ok = 0;
                break;
            }
        if (ok)
        {
            cout << g;
            break;
        }
    }
}
