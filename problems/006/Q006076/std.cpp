#include <bits/stdc++.h>
using namespace std;
long long phi(long long n)
{
    long long ans = n;
    for (long long p = 2; p * p <= n; ++p)
        if (n % p == 0)
        {
            ans -= ans / p;
            while (n % p == 0)
                n /= p;
        }
    if (n > 1)
        ans -= ans / n;
    return ans;
}
int main()
{
    int n;
    cin >> n;
    vector<long long> d;
    for (int i = 1; i * i <= n; ++i)
        if (n % i == 0)
        {
            d.push_back(i);
            if (i * i != n)
                d.push_back(n / i);
        }
    sort(d.begin(), d.end());
    cout << d.size() << "\n";
    for (auto x : d)
        cout << x << " " << phi(x) * (2 + n - n / x) * x / 2 << "\n";
}
