#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, k;
    int d;
    cin >> n >> d >> k;
    if (n < d + 1 || (k == 1 && n > 2))
    {
        puts("No");
        return 0;
    }
    long long s = d % 2 ? 2 : 1, x = d % 2 ? 2 * (k - 1) : k;
    for (int i = 1; i <= d / 2 && s < n; ++i)
    {
        s += x;
        if (k > 1 && x > n / (k - 1))
            x = n;
        else
            x *= k - 1;
    }
    puts(s >= n ? "Yes" : "No");
}
