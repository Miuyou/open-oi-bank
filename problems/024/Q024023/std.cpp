#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
int a[N], c[N];
int main()
{
    int n, b;
    cin >> n >> b;
    int l = 1;
    long long ans = 0;
    __int128 w = 1;
    for (int r = 1; r <= n; ++r)
    {
        cin >> a[r];
        ++c[a[r]];
        w = w * (r - l + 1) / c[a[r]];
        while (w > (1LL << b))
        {
            w = w * c[a[l]] / (r - l + 1);
            --c[a[l]];
            ++l;
        }
        ans += r - l + 1;
    }
    cout << ans;
}
