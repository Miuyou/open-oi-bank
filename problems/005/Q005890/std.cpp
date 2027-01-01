#include <bits/stdc++.h>
using namespace std;
int c[100010];
int main()
{
    int n, z = 0;
    long long ans = 0;
    cin >> n;
    for (int i = 1, x; i <= n; ++i)
    {
        cin >> x;
        if (!x)
        {
            ans += i - 1;
            ++z;
            continue;
        }
        for (int j = 2; j * j <= x; ++j)
            while (x % (j * j) == 0)
                x /= j * j;
        ans += c[x] + z;
        ++c[x];
    }
    cout << ans;
}
