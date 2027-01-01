#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N];
int main()
{
    int n, k, ans = 0;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
        scanf("%d", &a[i]);
    for (int j = 29; j >= 0; --j)
    {
        int x = ans | (1 << j), cnt = 0;
        for (int i = 1; i <= n; ++i)
            if ((a[i] & x) == x)
                ++cnt;
        if (cnt >= k)
            ans = x;
    }
    cout << ans;
}
