#include <bits/stdc++.h>
using namespace std;
int p[200010];
long long power(long long a, long long n, long long m)
{
    long long s = 1;
    while (n)
    {
        if (n & 1)
            s = s * a % m;
        a = a * a % m;
        n >>= 1;
    }
    return s;
}
int main()
{
    long long n, m;
    int k;
    cin >> n >> k >> m;
    int c = 0;
    for (int i = 1; i <= k; ++i)
    {
        scanf("%d", &p[i]);
        if (p[i] == i)
            ++c;
    }
    long long total = power(k, n, 2 * m), f = power(k, n / 2, 2 * m);
    if (n & 1)
        f = f * c % (2 * m);
    cout << f % m << " " << (total - f + 2 * m) % (2 * m) / 2 << "\n";
}
