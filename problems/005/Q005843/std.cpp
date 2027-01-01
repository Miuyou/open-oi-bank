#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    int k;
    cin >> n >> k;
    vector<long long> a;
    for (long long i = 1; i * i <= n; ++i)
        if (n % i == 0)
            a.push_back(i);
    int m = a.size(), len = 2 * m - (a.back() * a.back() == n);
    if (k > len)
    {
        puts("-1");
        return 0;
    }
    long long x = k <= m ? a[k - 1] : n / a[len - k];
    cout << x << " " << n / x;
}
