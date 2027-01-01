#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long n, ans = 1;
    int p;
    cin >> n >> p;
    while (n)
    {
        ans *= n % p + 1;
        n /= p;
    }
    cout << ans;
}
