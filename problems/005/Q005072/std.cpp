#include <bits/stdc++.h>
using namespace std;
long long s[200010];
map<long long, int> c;
int main()
{
    int n, k, l, r;
    cin >> n >> k >> l >> r;
    long long ans = 0;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
        if (i >= l)
            ++c[s[i - l]];
        if (i > r)
            --c[s[i - r - 1]];
        ans += c[s[i] - k];
    }
    cout << ans;
}
