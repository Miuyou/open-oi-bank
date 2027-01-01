#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n;
    cin >> n;
    while (n % 2 == 0)
        n /= 2;
    int ans = 0;
    for (long long i = 1; i * i <= n; i += 2)
        if (n % i == 0)
            ans += i * i == n ? 1 : 2;
    cout << ans - 1;
}
