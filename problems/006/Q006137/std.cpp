#include <bits/stdc++.h>
using namespace std;
int main()
{
    long long l, r, ans = 0;
    cin >> l >> r;
    for (long long i = l, j; i <= r; i = j + 1)
    {
        long long q = r / i;
        j = r / q;
        ans += (j - i + 1) * (q - 1);
    }
    cout << ans;
}
