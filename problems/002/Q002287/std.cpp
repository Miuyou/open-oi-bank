#include <bits/stdc++.h>
using namespace std;
const int N = 200010;
long long s[N];
int main()
{
    int n, k;
    cin >> n >> k;
    for (int i = 1; i <= n; ++i)
    {
        int x;
        cin >> x;
        s[i] = s[i - 1] + x;
    }
    long long f = s[k], ans = f;
    for (int i = k + 1; i <= n; ++i)
    {
        f = max(s[i] - s[i - k], f + (s[i] - s[i - 1]));
        ans = max(ans, f);
    }
    cout << ans;
}
