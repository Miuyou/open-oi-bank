#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    long long b, ans = 0;
    cin >> n >> b;
    for (int i = n; i >= 1; --i)
    {
        long long x;
        cin >> x;
        if (i * x <= b)
        {
            b -= i * x;
            ans += x;
        }
    }
    cout << ans << ' ' << b;
}
