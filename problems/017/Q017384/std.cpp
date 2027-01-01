#include <bits/stdc++.h>
using namespace std;
long long a[200010];
int main()
{
    int n;
    long long c;
    cin >> n >> c;
    for (int i = 1; i <= n; ++i)
        cin >> a[i];
    sort(a + 1, a + n + 1);
    long long sum = 0, p = 0, q = 1;
    for (int i = n; i >= 1; --i)
    {
        sum += a[i];
        long long k = n - i + 1;
        if (sum - k * a[i] > n * c)
            break;
        p = sum - c * (n - k);
        q = k;
    }
    long long d = gcd(p, q);
    cout << p / d << " " << q / d;
}
