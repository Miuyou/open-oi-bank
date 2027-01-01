#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, l = 1, last[30] = {};
    cin >> n;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        for (int j = 0; j < 30; ++j)
            if ((x >> j) & 1)
            {
                l = max(l, last[j] + 1);
                last[j] = i;
            }
        ans += i - l + 1;
    }
    cout << ans;
}
