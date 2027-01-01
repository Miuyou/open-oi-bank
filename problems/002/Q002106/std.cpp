#include <bits/stdc++.h>
using namespace std;
int main()
{
    int n, cnt[30] = {};
    cin >> n;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        scanf("%d", &x);
        for (int j = 0; j < 30; ++j)
            cnt[j] += (x >> j) & 1;
    }
    int ans = 0;
    for (int j = 0; j < 30; ++j)
        if (cnt[j] % 3 == 2)
            ans |= 1 << j;
    cout << ans;
}
