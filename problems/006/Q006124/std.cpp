#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, m, ans = 0;
    cin >> n >> m;
    for (long long i = 1, j; i <= min(n, m); i = j + 1)
    {
        long long a = n / i, b = m / i;
        j = min(n / a, m / b);
        ans += (j - i + 1) * a * b;
    }
    cout << ans;
}
