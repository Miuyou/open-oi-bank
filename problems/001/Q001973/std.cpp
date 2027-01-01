#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n;
    cin >> n;
    vector<bool> bad(n / 2 + 1);
    long long ans = n - 1;
    for (int p = 3; p <= n; p += 2)
    {
        if (bad[p / 2])
            continue;
        ans += n - p + 1;
        if (p > n / p)
            continue;
        for (int x = p * p; x <= n; x += 2 * p)
            bad[x / 2] = true;
    }
    cout << ans;
}
